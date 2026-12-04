#include <bits/stdc++.h>

using namespace std;

#define int long long

void solve()
{
	int n;
	cin >> n;
	vector<vector<int> > adj(n);
	for (int i = 0; i < n - 1; i++) {
		int u, v;
		cin >> u >> v;
		u--;
		v--;
		adj[u].push_back(v);
		adj[v].push_back(u);
	}
	vector<bool> visited(n, false);
	vector<int> d(n);
	queue<int> q;
	q.push(0);
	d[0] = 0;
	while (!q.empty()) {
		int u = q.front();
		q.pop();
		if (visited[u])
			continue;
		visited[u] = true;
		for (auto v : adj[u]) {
			if (visited[v])
				continue;
			q.push(v);
			d[v] = d[u] + 1;
		}
	}
	double res = 0;
	for (int i = 0; i < n; i++)
		res += 1. / (double)(d[i] + 1);
	cout << fixed << setprecision(10) << res << '\n';
}

signed main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);

	solve();
}
