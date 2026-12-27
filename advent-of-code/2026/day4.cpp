#include <bits/stdc++.h>

using namespace std;

#define int long long

int cost(string s)
{
	int n = s.size();
	set<int> st;
	for (int k = 1; k <= n; k++) {
		bool ok = true;
		for (int i = 0; i < k; i++) {
			st.clear();
			for (int j = i; j < n; j += k) {
				if (s[j] != '?')
					st.insert(s[j]);
			}
			if (st.size() >= 2) {
				ok = false;
				break;
			}
		}
		if (ok)
			return k;
	}
	return n;
}

void solve()
{
	string s;
	int total = 0;
	while (cin >> s)
		total += cost(s);
	cout << total << '\n';
}

signed main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);

	solve();
}
