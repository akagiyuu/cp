#include <bits/stdc++.h>

using namespace std;

#define int long long
#define ii pair<int, int>
#define fi first
#define se second

const int MOD = 1000000007;

int add(int x, int y)
{
	x += y;
	if (x >= MOD)
		x -= MOD;
	return x;
}
int sub(int x, int y)
{
	x -= y;
	if (x < 0)
		x += MOD;
	return x;
}
int powmod(int x, int e)
{
	int r = 1;
	while (e) {
		if (e & 1)
			r = r * x % MOD;
		x = x * x % MOD;
		e >>= 1;
	}
	return r;
}

vector<ii> factorize(int n)
{
	vector<ii> f;
	for (int i = 2; i * i <= n; i++) {
		if (n % i != 0)
			continue;
		int cnt = 0;
		while (n % i == 0) {
			n /= i;
			cnt++;
		}
		f.push_back({ i, cnt });
	}
	if (n > 1)
		f.push_back({ n, 1 });
	return f;
}

int calc(int i, int mu, int d, int s, const vector<ii> &f)
{
	int n = f.size();
	if (i == n) {
		if (s % d != 0)
			return 0;
		return mu * powmod(2, s / d - 1) % MOD;
	}

	int res = 0;
	int p = 1;
	for (int e = 0; e <= f[i].se; e++) {
		int tmp = mu;
		if (e == 1)
			tmp = tmp * (MOD - 1) % MOD;
		else if (e > 1)
			tmp = 0;
		res = add(res, calc(i + 1, tmp, d * p, s, f));
		p *= f[i].fi;
	}
	return res;
}

int solve()
{
	int x, y;
	cin >> x >> y;
	if (y % x != 0)
		return 0;

	int s = y / x;

	auto f = factorize(s);
	return calc(0, 1, 1, s, f);

	// vector<int> mo(s + 1, 0);
	// mo[1] = 1;
	// for (int i = 1; i <= s; i++)
	// 	for (int j = 2 * i; j <= s; j += i)
	// 		mo[j] = sub(mo[j], mo[i]);
	//
	// int res = 0;
	// for (int d = 1; d * d <= s; d++) {
	// 	if (s % d != 0)
	// 		continue;
	// 	res = add(res, mo[d] * powmod(2, s / d - 1) % MOD);
	//
	// 	if (s / d != d)
	// 		res = add(res, mo[s / d] * powmod(2, d - 1) % MOD);
	// }
	// return res;
}

signed main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);

	cout << solve() << '\n';
}
