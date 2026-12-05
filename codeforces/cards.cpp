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

void solve()
{
	int n, m, k;
	cin >> n >> m >> k;
	vector<int> p(k + 1, 0), np(k + 1, 0);
	p[0] = 1;
	for (int i = 1; i <= k; i++) {
		np[0] = 0;
		for (int j = 1; j <= i; j++)
			np[j] = add(p[j - 1], j * p[j] % MOD);
		swap(p, np);
	}
	int res = 0;
	for (int i = 0; i <= min(n, k); i++) {
		int cur = p[i] * inverse(powmod(m, i)) % MOD;
		for (int j = n - i + 1; j <= n; j++)
			cur = cur * j % MOD;
		res = add(res, cur);
	}
	cout << res << '\n';
}

signed main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);

	solve();
}
