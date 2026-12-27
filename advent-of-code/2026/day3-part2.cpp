#include <bits/stdc++.h>

using namespace std;

#define int long long

void solve()
{
	string s;
	vector<string> grid;
	while (cin >> s)
		grid.push_back(s);
	int n = grid.size();
	int m = grid[0].size();
	int cnt = 0;
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < m; j++) {
			if (grid[i][j] == '.')
				continue;
			for (int d = 1; d < min(n - i, m - j); d++) {
				cnt += grid[i][j + d] == '#' && grid[i + d][j] == '#' && grid[i + d][j + d] == '#';
			}
		}
	}
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < m; j++) {
			if (grid[i][j] == '.')
				continue;
			for (int di = 1; di < n - i; di++) {
				for (int dj = 1; dj < m - j; dj++) {
					if (grid[i + di][j + dj] == '.')
						continue;
					if (i < dj || j + di >= m || grid[i - dj][j + di] == '.')
						continue;
					if (i + di - dj < 0 || i + di - dj >= n || j + di + dj >= m ||
					    grid[i + di - dj][j + di + dj] == '.')
						continue;
					cnt++;
				}
			}
		}
	}
	cout << cnt << '\n';
}

signed main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);

	solve();
}
