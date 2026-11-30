#include <bits/stdc++.h>

using namespace std;

#define int long long

const int MOD = 1000000007;
const int N = 1e5 + 7;

int phi[N];
vector<int> divisors[N];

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

void build()
{
	for (int i = 0; i < N; i++)
		phi[i] = i;
	for (int i = 2; i < N; i++) {
		if (phi[i] != i)
			continue;
		for (int j = i; j < N; j += i)
			phi[j] -= phi[j] / i;
	}
	for (int i = 1; i < N; i++)
		for (int j = i; j < N; j += i)
			divisors[j].push_back(i);
}
void solve()
{
	int n;
	cin >> n;
	vector<int> a(n + 1);
	for (int i = 1; i <= n; i++)
		cin >> a[i];
	int res = 0;
	vector<int> cnt(N, 0);
	vector<int> ks;
	for (int d = 1; d <= n; d++) {
		ks.clear();
		for (int i = d; i <= n; i += d) {
			for (auto k : divisors[a[i]]) {
				if (cnt[k] == 0)
					ks.push_back(k);
				cnt[k]++;
			}
		}

		for (auto k : ks) {
			int cur = cnt[k] * cnt[k] % MOD;
			cur = cur * phi[d] % MOD;
			cur = cur * phi[k] % MOD;
			res = add(res, cur);
			cnt[k] = 0;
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
