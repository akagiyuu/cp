#include <bits/stdc++.h>

using namespace std;

#define int long long
#define ii pair<int, int>
#define fi first
#define se second

const int N = 1e6 + 7;

vector<int> find_dist(int r, int n, const vector<vector<int> > &adj)
{
	vector<int> dist(n, -1);
	queue<int> q;
	dist[r] = 0;
	q.push(r);

	while (!q.empty()) {
		auto u = q.front();
		q.pop();
		for (auto v : adj[u]) {
			if (dist[v] != -1)
				continue;
			dist[v] = dist[u] + 1;
			q.push(v);
		}
	}
	return dist;
}

ii transform(ii p, int mask, int len)
{
	int i = p.fi, j = p.se;
	if (mask & 1)
		swap(i, j);
	if (mask & 2)
		i = len - i;
	if (mask & 4)
		j = len - j;
	return { i, j };
}

void solve()
{
	vector<vector<int> > adj(N);
	string s;
	int x;
	cin >> x;
	vector<ii> real_cords(3);
	for (int i = 0; i < 3; i++) {
		char c;
		int x, y;
		cin >> x >> c >> y;
		real_cords[i] = { x, y };
	}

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

	int r = -1;
	for (int u = 0; u < n; u++) {
		if (adj[u].size() == 2) {
			r = u;
			break;
		}
	}

	auto dist_a = find_dist(r, n, adj);

	int h = -1;
	for (int u = 0; u < n; u++) {
		if (u == r || adj[u].size() != 2)
			continue;
		if (h == -1 || dist_a[u] < dist_a[h])
			h = u;
	}

	auto dist_b = find_dist(h, n, adj);
	int len = dist_a[h];

	vector<ii> cord(n);
	for (int u = 0; u < n; u++) {
		cord[u] = {
			(dist_a[u] + dist_b[u] - len) / 2,
			(dist_a[u] - dist_b[u] + len) / 2
		};
	}

	for (int mask = 0; mask < 8; mask++) {
		vector<ii> pos(3);
		for (int i = 0; i < 3; i++)
			pos[i] = transform(cord[i], mask, len);

		int di = real_cords[0].fi - pos[0].fi;
		int dj = real_cords[0].se - pos[0].se;

		bool ok = true;
		for (int i = 1; i < 3; i++) {
			if (pos[i].fi + di != real_cords[i].fi ||
			    pos[i].se + dj != real_cords[i].se) {
				ok = false;
				break;
			}
		}

		if (ok) {
			auto p = transform(cord[x - 1], mask, len);
			cout << p.fi + di << ',' << p.se + dj << '\n';
			break;
		}
	}
}

signed main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);

	solve();
}
