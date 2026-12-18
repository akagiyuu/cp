#include <bits/stdc++.h>

using namespace std;

#define int long long

const int INF = 1e18;

struct SegTree {
	int n;
	vector<int> mxs;
	vector<int> p;
	SegTree(const vector<int> &_p)
	{
		n = _p.size();
		p = _p;
		p.push_back(-INF);
		mxs.resize(4 * n);
		build(1, 0, n - 1);
	}
	void build(int id, int tl, int tr)
	{
		if (tl == tr) {
			mxs[id] = tl;
			return;
		}
		int tmid = (tl + tr) / 2;
		build(2 * id, tl, tmid);
		build(2 * id + 1, tmid + 1, tr);
		if (p[mxs[2 * id]] > p[mxs[2 * id + 1]])
			mxs[id] = mxs[2 * id];
		else
			mxs[id] = mxs[2 * id + 1];
	}
	int get(int id, int tl, int tr, int l, int r)
	{
		if (l > r)
			return n;
		if (tl == l && tr == r)
			return mxs[id];
		int tmid = (tl + tr) / 2;
		int left = get(2 * id, tl, tmid, l, min(r, tmid));
		int right = get(2 * id + 1, tmid + 1, tr, max(l, tmid + 1), r);
		if (p[left] > p[right])
			return left;
		else
			return right;
	}
	int get(int l, int r)
	{
		return get(1, 0, n - 1, l, r);
	}
};

void solve()
{
	int n, q;
	cin >> n >> q;
	vector<int> p(n);
	for (int i = 0; i < n; i++)
		cin >> p[i];

	SegTree st(p);
	while (q--) {
		int l, r;
		cin >> l >> r;
		l--;
		r--;
		auto mx = st.get(l, r);
		int cnt_left = mx - l;
		int cnt_right = r - mx;

		int res = 0;
		if (cnt_left == 0 || cnt_right == 0)
			res = 0;
		else if (cnt_left % 2 == cnt_right % 2)
			res = 1;
		else
			res = 0;
		if (res == 0)
			cout << "Adilson\n";
		else
			cout << "Reginaldo\n";
	}
}

signed main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);

	solve();
}
