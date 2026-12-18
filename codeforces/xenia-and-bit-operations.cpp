#include <bits/stdc++.h>

using namespace std;

#define int long long

struct SegTree {
	int n;
	vector<int> t;

	SegTree(const vector<int> &a)
	{
		n = a.size();
		t.assign(4 * n, 0);
		build(1, 0, n - 1, a);
	}
	void build(int id, int tl, int tr, const vector<int> &a)
	{
		if (tl == tr) {
			t[id] = a[tl];
			return;
		}
		int tmid = (tl + tr) / 2;
		build(2 * id, tl, tmid, a);
		build(2 * id + 1, tmid + 1, tr, a);
		if (__lg(tr - tl + 1) % 2 == 1)
			t[id] = t[2 * id] | t[2 * id + 1];
		else
			t[id] = t[2 * id] ^ t[2 * id + 1];
	}
	void update(int id, int tl, int tr, int i, int v)
	{
		if (tl == tr) {
			t[id] = v;
			return;
		}
		int tmid = (tl + tr) / 2;
		if (i <= tmid)
			update(2 * id, tl, tmid, i, v);
		else
			update(2 * id + 1, tmid + 1, tr, i, v);
		if (__lg(tr - tl + 1) % 2 == 1)
			t[id] = t[2 * id] | t[2 * id + 1];
		else
			t[id] = t[2 * id] ^ t[2 * id + 1];
	}
	void update(int i, int v)
	{
		update(1, 0, n - 1, i, v);
	}
};

void solve()
{
	int n, m;
	cin >> n >> m;
	n = 1ll << n;
	vector<int> a(n);
	for (int i = 0; i < n; i++)
		cin >> a[i];

	SegTree st(a);
	while (m--) {
		int i, v;
		cin >> i >> v;
		i--;
		st.update(i, v);
		cout << st.t[1] << '\n';
	}
}

signed main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);

	solve();
}
