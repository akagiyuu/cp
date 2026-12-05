#include <bits/stdc++.h>
#include <cassert>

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
	int n, m, rb, cb, rd, cd, p;
	cin >> n >> m >> rb >> cb >> rd >> cd >> p;
	rb--;
	cb--;
	rd--;
	cd--;
	p = p * inverse(100) % MOD;
	int q = sub(1, p);
	int N = 2 * (n - 1);
	int M = 2 * (m - 1);

	int T = N * M;
	vector<int> rs;
	for (int r = 0; r < T; r++) {
		int x = (rb + r) % N;
		int y = (cb + r) % M;
		if (x == rd || x == (N - rd) || y == cd || y == (M - cd))
			rs.push_back(r);
	}
	// for (auto r : rs)
	// 	cout << r << ' ';
	// cout << '\n';
	int x = rs.size();
	int res = 0;
	int qpow = 1;
	for (int i = 0; i < x; i++) {
		res = add(res, qpow * rs[i] % MOD);
		qpow = qpow * q % MOD;
	}
	res = res * p % MOD;
	res = add(res, T * qpow % MOD);
	res = res * inverse(sub(1, qpow)) % MOD;
	cout << res << '\n';
}

signed main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);

	int t;
	cin >> t;
	while (t--)
		solve();
}
