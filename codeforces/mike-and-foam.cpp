#include <bits/stdc++.h>
#include <cassert>

using namespace std;

#define int long long

const int M = 5e5 + 7;

void solve()
{
	int n, q;
	cin >> n >> q;
	vector<int> a(n);
	for (int i = 0; i < n; i++)
		cin >> a[i];

	vector<vector<int> > divisors(M);
	vector<int> mu(M, 0);
	mu[1] = 1;
	for (int i = 1; i < M; i++) {
		for (int j = i; j < M; j += i) {
			divisors[j].push_back(i);
			if (j > i)
				mu[j] -= mu[i];
		}
	}

	int res = 0;
	vector<int> cnt(M, 0);
	vector<bool> exist(n, false);
	vector<int> f(M, 0);
	while (q--) {
		int i;
		cin >> i;
		i--;
		int x = a[i];

		bool is_add = !exist[i];
		if (is_add) {
			cnt[x]++;
			exist[i] = true;
		} else {
			cnt[x]--;
			exist[i] = false;
		}
		// int res = 0;
		// for (int d = 1; d < M; d++) {
		// 	int s = 0;
		// 	for (int k = 1; k < M / d; k++) {
		// 		s += cnt[k * d];
		// 	}
		// 	res += mu[d] * s * s;
		// }
		for (auto d : divisors[x]) {
			res -= mu[d] * f[d] * f[d];

			if (is_add)
				f[d]++;
			else
				f[d]--;

			res += mu[d] * f[d] * f[d];
		}
		cout << (res - cnt[1]) / 2 << '\n';
	}
}

signed main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);

	solve();
}
