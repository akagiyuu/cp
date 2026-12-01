#include <bits/stdc++.h>

using namespace std;

#define int long long

const int MOD = 998244353;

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
int inverse(int x)
{
	return powmod(x, MOD - 2);
}

int solve()
{
	int n, m, l, r;
	cin >> n >> m >> l >> r;

	int N = n * m;
	if (N % 2 == 1)
		return powmod(r - l + 1, N);

	vector<int> c(2);
	c[0] = r / 2 - (l - 1) / 2;
	c[1] = r - l + 1 - c[0];

	int res = powmod(add(c[0], c[1]), N);
	res = add(res, powmod(sub(c[0], c[1]), N));
	res = res * inverse(2) % MOD;

	return res;
}

signed main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);

	cout << solve() << '\n';
}
