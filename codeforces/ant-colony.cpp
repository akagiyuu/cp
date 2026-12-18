#include <bits/stdc++.h>

using namespace std;

#define int long long
#define ii pair<int, int>
#define fi first
#define se second

struct SegTree {
	int n;
	vector<ii> t;
	SegTree(const vector<int> &s)
	{
		n = s.size();
		t.resize(4 * n);
		build(1, 0, n - 1, s);
	}
	ii merge(const ii &l, const ii &r)
	{
		if (l.fi == -1)
			return r;
		if (r.fi == -1)
			return l;

		int g = __gcd(l.fi, r.fi);
		int cnt = 0;
		if (l.fi == g)
			cnt += l.se;
		if (r.fi == g)
			cnt += r.se;
		return { g, cnt };
	}
	void build(int id, int tl, int tr, const vector<int> &s)
	{
		if (tl == tr) {
			t[id] = { s[tl], 1 };
			return;
		}
		int tmid = (tl + tr) / 2;
		build(2 * id, tl, tmid, s);
		build(2 * id + 1, tmid + 1, tr, s);

		t[id] = merge(t[2 * id], t[2 * id + 1]);
	}
	ii get(int id, int tl, int tr, int l, int r)
	{
		if (l > r)
			return { -1, 0 };
		if (tl == l && tr == r)
			return t[id];
		int tmid = (tl + tr) / 2;
		auto left = get(2 * id, tl, tmid, l, min(r, tmid));
		auto right = get(2 * id + 1, tmid + 1, tr, max(l, tmid + 1), r);
		return merge(left, right);
	}
	ii get(int l, int r)
	{
		return get(1, 0, n - 1, l, r);
	}
};

void solve()
{
	int n;
	cin >> n;
	vector<int> s(n);
	for (int i = 0; i < n; i++)
		cin >> s[i];
	SegTree st(s);
	int t;
	cin >> t;
	while (t--) {
		int l, r;
		cin >> l >> r;
		l--;
		r--;
		cout << r - l + 1 - st.get(l, r).se << '\n';
	}
}

signed main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);

	solve();
}
