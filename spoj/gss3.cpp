#include <bits/stdc++.h>

using namespace std;

#define int long long

const int INF = 1e14;

struct dat {
	int sum, max_sum, max_pref_sum, max_suf_sum;
	dat()
	{
		sum = 0;
		max_sum = -INF;
		max_pref_sum = -INF;
		max_suf_sum = -INF;
	}
};
dat merge(const dat &l, const dat &r)
{
	dat res;

	res.sum = l.sum + r.sum;
	res.max_pref_sum = max(l.max_pref_sum, l.sum + r.max_pref_sum);
	res.max_suf_sum = max(r.max_suf_sum, r.sum + l.max_suf_sum);

	res.max_sum = max(l.max_sum, r.max_sum);
	res.max_sum = max(res.max_sum, l.max_suf_sum + r.max_pref_sum);

	return res;
}

struct SegTree {
	int n;
	vector<dat> t;

	SegTree(const vector<int> &a)
	{
		n = a.size();
		t.resize(4 * n);
		build(1, 0, n - 1, a);
	}
	void build(int id, int tl, int tr, const vector<int> &a)
	{
		if (tl == tr) {
			t[id].sum = t[id].max_sum = t[id].max_pref_sum = t[id].max_suf_sum = a[tl];
			return;
		}

		int tmid = (tl + tr) / 2;
		build(2 * id, tl, tmid, a);
		build(2 * id + 1, tmid + 1, tr, a);
		t[id] = merge(t[2 * id], t[2 * id + 1]);
	}
	dat get(int id, int tl, int tr, int l, int r)
	{
		if (l > r)
			return dat();
		if (tl == l && tr == r)
			return t[id];
		int tmid = (tl + tr) / 2;
		auto left = get(2 * id, tl, tmid, l, min(r, tmid));
		auto right = get(2 * id + 1, tmid + 1, tr, max(l, tmid + 1), r);
		return merge(left, right);
	}
	dat get(int l, int r) {
		return get(1, 0, n - 1, l, r);
	}
	void update(int id, int tl, int tr, int i, int v) {
		if(tl == tr) {
			t[id].sum = t[id].max_sum = t[id].max_pref_sum = t[id].max_suf_sum = v;
			return;
		}
		int tmid = (tl + tr) / 2;
		if(i <= tmid) update(2 * id, tl, tmid, i, v);
		else update(2 * id + 1, tmid + 1, tr, i , v);
		t[id] = merge(t[2 * id], t[2 * id + 1]);
	}
	void update(int i, int v) {
		update(1, 0, n - 1, i, v);
	}
};

void solve()
{
	int n;
	cin >> n;
	vector<int> a(n);
	for(int i = 0; i < n; i++) cin >> a[i];

	SegTree st(a);

	int m;
	cin >> m;
	while(m--) {
		int type;
		cin >> type;
		if(type == 0) {
			int i, v;
			cin >> i >> v;
			i--;
			st.update(i, v);
		} else {
			int l, r;
			cin >> l >> r;
			l--;
			r--;
			cout << st.get(l, r).max_sum << '\n';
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
