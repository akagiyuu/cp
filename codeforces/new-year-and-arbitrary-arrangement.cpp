#include <bits/stdc++.h>

using namespace std;

#define int long long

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
int inverse(int x)
{
	return powmod(x, MOD - 2);
}

void solve()
{
	int k, pa, pb;
	cin >> k >> pa >> pb;

	int p = pa * inverse(add(pa, pb)) % MOD;
	int q = sub(1, p);

	vector<vector<int> > dp(k, vector<int>(k, 0));
	dp[0][0] = 1;
	for (int d = 0; d < k; d++) {
		int conv = dp[d][0];
		for (int a = 1; a + d < k; a++) {
			conv = add(p * conv % MOD, dp[d][a]);
			dp[d + a][a] = conv * q % MOD;
		}
	}
	int res = 0;
	for (int ab = 0; ab < k; ab++) {
		for (int a = 0; a <= ab; a++) {
			int t = max(k - a - ab, 0ll);
			int cur = add(add(a, ab), t) * inverse(p) % MOD;
			cur = add(cur, inverse(q));
			cur = cur * powmod(p, t) % MOD;
			cur = cur * dp[ab][a] % MOD;
			res = add(res, cur);
		}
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
