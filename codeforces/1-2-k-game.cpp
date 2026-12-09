#include <bits/stdc++.h>

using namespace std;

#define int long long

bool solve()
{
	int n, k;
	cin >> n >> k;
	// vector<int> g(n + 1);
	// g[0] = 0;
	// for (int i = 1; i <= n; i++) {
	// 	set<int> s;
	// 	for (auto j : { 1ll, 2ll, k }) {
	// 		if (i - j < 0)
	// 			continue;
	// 		s.insert(g[i - j]);
	// 	}
	// 	int mex = 0;
	// 	while (s.find(mex) != s.end())
	// 		mex++;
	// 	g[i] = mex;
	// }
	// for (int i = 0; i <= n; i++)
	// 	cout << g[i] << '\n';
	// return false;
	if (k % 3 != 0)
		return n % 3 != 0;
	n %= k + 1;
	if (n == k)
		return 1;
	else
		return n % 3 != 0;
}

signed main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);

	int t;
	cin >> t;
	while (t--) {
		if (solve())
			cout << "Alice\n";
		else
			cout << "Bob\n";
	}
}
