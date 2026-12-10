#include <bits/stdc++.h>

using namespace std;

#define int long long
#define ii pair<int, int>

map<ii, int> cache;

int g(int s, int mask)
{
	if (s == 0)
		return 0;
	auto it = cache.find({ s, mask });
	if (it != cache.end())
		return it->second;

	set<int> prev;
	for (int i = 1; i <= s; i++) {
		if ((mask >> i) & 1)
			continue;
		prev.insert(g(s - i, mask | (1ll << i)));
	}
	int mex = 0;
	while (prev.find(mex) != prev.end())
		mex++;
	cache[{ s, mask }] = mex;
	return mex;
}

void solve()
{
	int n;
	cin >> n;
	int res = 0;
	for (int i = 0; i < n; i++) {
		int x;
		cin >> x;
		res ^= g(x, 0);
	}
	if (res == 0)
		cout << "YES\n";
	else
		cout << "NO\n";
}

signed main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);

	solve();
}
