#include <bits/stdc++.h>

using namespace std;
#define int long long
#define ii pair<int, int>

const int N = 3;

void solve()
{
	map<int, int> cnt;
	int x;
	while (cin >> x)
		cnt[x]++;
	priority_queue<ii, vector<ii>, greater<ii> > pq;
	for (auto [x, c] : cnt) {
		pq.push({ c, x });
		while (pq.size() > N)
			pq.pop();
	}
	int res = 1;
	while (!pq.empty()) {
		res *= pq.top().second;
		pq.pop();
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
