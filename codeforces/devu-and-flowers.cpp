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
	int n, s;
	cin >> n >> s;
	vector<int> f(n);
	for (int i = 0; i < n; i++)
		cin >> f[i];

	int scale = 1;
	for (int i = 2; i < n; i++)
		scale = scale * i % MOD;
	scale = inverse(scale);
	auto C = [&](int N, int K) {
		if (K < 0 || K > N)
			return 0ll;
		int res = 1;
		for (int i = N - K + 1; i <= N; i++)
			res = res * (i % MOD) % MOD;
		return res * scale % MOD;
	};

	int res = 0;
	for (int mask = 0; mask < (1ll << n); mask++) {
		int N = s + n - __builtin_popcount(mask) - 1;
		for (int i = 0; i < n; i++)
			if ((mask >> i) & 1)
				N -= f[i];
		if (__builtin_popcount(mask) % 2 == 0)
			res = add(res, C(N, n - 1));
		else
			res = sub(res, C(N, n - 1));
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
