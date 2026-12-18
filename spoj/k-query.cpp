#include <bits/stdc++.h>

using namespace std;

#define int long long

struct SegTree {
	int n;
	vector<vector<int> > t;

	SegTree(const vector<int> &a)
	{
		n = a.size();
		t.resize(4 * n);
		build(1, 0, n - 1, a);
	}
	void build(int id, int tl, int tr, const vector<int> &a)
	{
		if (tl == tr) {
			t[id].push_back(a[tl]);
			return;
		}
		int tmid = (tl + tr) / 2;
		build(2 * id, tl, tmid, a);
		build(2 * id + 1, tmid + 1, tr, a);
		t[id].resize(t[2 * id].size() + t[2 * id + 1].size());
		merge(t[2 * id].begin(), t[2 * id].end(), t[2 * id + 1].begin(), t[2 * id + 1].end(), t[id].begin());
	}
	int get(int id, int tl, int tr, int l, int r, int k)
	{
		if (l > r)
			return 0;
		if (tl == l && tr == r)
			return t[id].size() - (upper_bound(t[id].begin(), t[id].end(), k) - t[id].begin());

		int tmid = (tl + tr) / 2;
		auto left = get(2 * id, tl, tmid, l, min(r, tmid), k);
		auto right = get(2 * id + 1, tmid + 1, tr, max(l, tmid + 1), r, k);
		return left + right;
	}
	int get(int l, int r, int k)
	{
		return get(1, 0, n - 1, l, r, k);
	}
};

void solve()
{
	int n;
	cin >> n;
	vector<int> a(n);
	for (int i = 0; i < n; i++)
		cin >> a[i];
	SegTree st(a);
	int q;
	cin >> q;
	while (q--) {
		int i, j, k;
		cin >> i >> j >> k;
		i--;
		j--;
		cout << st.get(i, j, k) << '\n';
	}
}

signed main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);

	solve();
}
