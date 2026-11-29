#include <bits/stdc++.h>

using namespace std;

#define int long long

const int MOD = 1000000007;
const int N = 256;

int c[N][N + 1];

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
	e %= MOD - 1;
	int r = 1;
	while (e) {
		if (e & 1)
			r = r * x % MOD;
		x = x * x % MOD;
		e >>= 1;
	}
	return r;
}

void build()
{
	for (int i = 0; i < N; i++) {
		c[i][0] = 1;
		for (int j = 1; j <= i; j++)
			c[i][j] = add(c[i - 1][j], c[i - 1][j - 1]);
	}
}
int C(int n, int k)
{
	if (k < 0 || k > n)
		return 0;
	return c[n][k];
}

void solve()
{
	int n, k;
	cin >> n >> k;
	int res = 0;
	for (int r = 0; r <= n; r++) {
		for (int c = 0; c <= n; c++) {
			int cur = C(n, r) * C(n, c) % MOD;
			cur = cur * powmod(k, (n - r) * (n - c)) % MOD;
			cur = cur * powmod(k - 1, (r + c) * n - r * c) % MOD;
			if ((r + c) % 2 == 0)
				res = add(res, cur);
			else
				res = sub(res, cur);
		}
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
