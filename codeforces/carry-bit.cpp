#include <bits/stdc++.h>

using namespace std;

#define int long long

const int MOD = 1000000007;
const int N = 1e6 + 7;

int fact[N], ifact[N];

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
	if (e < 0)
		return 0;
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

void build()
{
	fact[0] = 1;
	for (int i = 1; i < N; i++)
		fact[i] = fact[i - 1] * i % MOD;
	ifact[N - 1] = inverse(fact[N - 1]);
	for (int i = N - 2; i >= 0; i--)
		ifact[i] = ifact[i + 1] * (i + 1) % MOD;
}
int C(int n, int k)
{
	if (k < 0 || k > n)
		return 0;
	return fact[n] * ifact[n - k] % MOD * ifact[k] % MOD;
}

void solve()
{
	int n, k;
	cin >> n >> k;
	// vector<vector<int> > f(n + 1, vector<int>(k + 1, 0)), g(n + 1, vector<int>(k + 1, 0));
	// f[0][0] = 1;
	// g[0][0] = 1;
	// for (int i = 1; i <= n; i++) {
	// 	for (int j = 0; j <= k; j++) {
	// 		f[i][j] = 3 * f[i - 1][j] % MOD;
	// 		if (j > 0)
	// 			f[i][j] = add(f[i][j], g[i - 1][j - 1]);
	// 		g[i][j] = f[i - 1][j] % MOD;
	// 		if (j > 0)
	// 			g[i][j] = add(g[i][j], 3 * g[i - 1][j - 1] % MOD);
	// 	}
	// }
	// cout << f[n][k] << '\n';
	if (k == 0) {
		cout << powmod(3, n) << '\n';
		return;
	}
	int res = 0;
	for (int c = 1; c <= k; c++) {
		int cur = powmod(3, n - 2 * c) * C(k - 1, c - 1) % MOD * C(n - k, c) % MOD;
		res = add(res, cur);
	}
	for (int c = 1; c <= k; c++) {
		int cur = powmod(3, n - 2 * c + 1) * C(k - 1, c - 1) % MOD * C(n - k, c - 1) % MOD;
		res = add(res, cur);
	}
	cout << res << '\n';
}

signed main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);

	build();
	solve();
}
