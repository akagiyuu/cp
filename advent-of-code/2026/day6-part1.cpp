#include <bits/stdc++.h>

using namespace std;

#define int long long

const int N = 1e6 + 7;

vector<int> find_dist(int r, int n, const vector<vector<int> > &adj)
{
	vector<int> dist(n, -1);
	queue<int> q;
	vector<bool> visited(n, false);
	dist[r] = 0;
	q.push(r);
	visited[r] = true;
	while (!q.empty()) {
		auto u = q.front();
		q.pop();
		for (auto v : adj[u]) {
			if (visited[v])
				continue;
			dist[v] = dist[u] + 1;
			visited[v] = true;
			q.push(v);
		}
	}
	return dist;
}

void solve()
{
	vector<vector<int> > adj(N);
	string s;
	int n = 0;
	while (cin >> s) {
		int u, v;
		char c;
		stringstream ss(s);
		ss >> u >> c;
		n = max(n, u);
		u--;
		while (ss >> v) {
			n = max(n, v);
			v--;
			adj[u].push_back(v);
			adj[v].push_back(u);
			ss.ignore(1);
		}
	}

	vector<vector<int> > dists;
	for (int u = 0; u < n; u++) {
		if (adj[u].size() != 2)
			continue;
		dists.push_back(find_dist(u, n, adj));
	}
	int res = -1;
	for (int u = 0; u < n; u++) {
		bool ok = true;
		for (int i = 1; i < (int)dists.size(); i++) {
			if (dists[i][u] != dists[0][u]) {
				ok = false;
				break;
			}
		}
		if (ok) {
			res = u;
			break;
		}
	}
	cout << res + 1 << '\n';
}

signed main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);

	solve();
}
