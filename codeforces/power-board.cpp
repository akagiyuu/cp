#include <bits/stdc++.h>

using namespace std;

#define int long long
#define ii pair<int, int>
#define fi first
#define se second

const int N = 1e6 + 7;
const int M = 20;

int lp[N];

void build()
{
	vector<int> pr;
	for (int i = 2; i < N; i++) {
		if (lp[i] == 0) {
			lp[i] = i;
			pr.push_back(i);
		}
		for (int j = 0; i * pr[j] < N; j++) {
			lp[i * pr[j]] = pr[j];
			if (pr[j] == lp[i])
				break;
		}
	}
}

int binpow(int x, int e)
{
	int r = 1;
	while (e) {
		if (e & 1)
			r = r * x;
		x = x * x;
		e >>= 1;
	}
	return r;
}
ii factorize(int x)
{
	vector<ii> f;
	while (x > 1) {
		int p = lp[x];
		int e = 0;
		while (x % p == 0) {
			x /= p;
			e++;
		}
		f.push_back({ p, e });
	}

	int g = 0;
	for (auto [_, e] : f)
		g = gcd(g, e);

	x = 1;
	for (auto [p, e] : f)
		x *= binpow(p, e / g);

	return { x, g };
}

void solve()
{
	int n, m;
	cin >> n >> m;

	vector<int> max_e(n + 1, 0);
	for (int i = 1; i <= n; i++) {
		auto [x, e] = factorize(i);
		max_e[x] = max(max_e[x], e);
	}

	vector<int> cnt(M, 0);
	vector<bool> used(M * m, false);
	for (int e = 1; e < M; e++) {
		for (int j = 1; j <= m; j++) {
			if (used[e * j])
				continue;
			used[e * j] = true;
			cnt[e]++;
		}
	}

	int res = 1;
	for (int x = 2; x <= n; x++) {
		if (max_e[x] == 0)
			continue;
		for (int e = 1; e <= max_e[x]; e++)
			res += cnt[e];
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
