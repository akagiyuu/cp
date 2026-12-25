#include <bits/stdc++.h>

using namespace std;

#define int long long

const int N = 6;
const char COLORS[N] = { 'r', 'o', 'y', 'g', 'b', 'v' };

int encode(char c)
{
	return find(COLORS, COLORS + N, c) - COLORS;
}

void solve()
{
	string r;
	cin >> r;

	vector<int> cnt(N, 0);
	for (auto c : r)
		cnt[encode(c)]++;
	cnt[0]++;
	vector<int> order = { 0 };
	for (int i = N - 1; i >= 1; i--)
		order.push_back(i);
	int res = 6 * r.size();
	for (int i = 0; i < N; i++) {
		if (cnt[order[i]] == 0)
			continue;
		for (int j = i + 1; j < N; j++) {
			if (cnt[order[j]] == 0)
				continue;
			int dist = (order[j] - order[i] + N) % N;
			res -= N - dist;
			break;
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
