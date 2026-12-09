#include <bits/stdc++.h>

using namespace std;

#define int long long
#define double long double

typedef complex<double> P;

const double PI = acos(-1);
const double EPS = 1e-8;

struct L {
	double a, b, c;
};
struct C {
	P p;
	double r;
	C(const P &p, double r)
		: p(p)
		, r(r)
	{
	}
};
struct Event {
	int type, id;
	double x;
};

double angle(const P &a)
{
	double ret = arg(a);
	return (ret >= 0) ? ret : ret + 2 * PI;
}
pair<double, double> angle_interval(double r, const C &c)
{
	double phi = angle(c.p);

	double d = abs(c.p);
	double theta = acos(clamp(d / (2. * r), -1.L, 1.L));
	return make_pair(phi - theta, phi + theta);
}
int count(double r, int k, const vector<P> &a)
{
	int n = a.size();
	vector<tuple<double, double, int> > intervals;
	int offset = 0;
	for (int i = 0; i < n; i++) {
		double d = abs(a[i]);
		if (d > 2. * r)
			continue;
		if (d == 0) {
			offset++;
			continue;
		}
		auto [left, right] = angle_interval(r, C(a[i], r));
		for (int shift = -1; shift <= 1; shift++) {
			double l = left + (double)shift * 2. * PI;
			double r = right + (double)shift * 2. * PI;
			if (l > 2. * PI || r < 0)
				continue;
			l = max(l, 0.L);
			r = min(r, 2. * PI);
			if (l > r)
				continue;
			intervals.push_back({ l, r, i });
		}
	}
	if (offset >= k)
		return offset;
	int m = intervals.size();
	if (m == 0)
		return offset;

	vector<Event> ev;
	for (int i = 0; i < m; i++) {
		auto [l, r, id] = intervals[i];
		ev.push_back(Event{ .type = 1, .id = id, .x = l });
		ev.push_back(Event{ .type = -1, .id = id, .x = r });
	}
	sort(ev.begin(), ev.end(), [](const Event &a, const Event &b) {
		if (a.x != b.x)
			return a.x < b.x;
		return a.type > b.type;
	});
	vector<bool> used(n, false);
	int i = 0;
	int max_cnt = 0;
	int cnt = 0;
	while (i < 2 * m) {
		double x = ev[i].x;
		while (i < 2 * m && ev[i].x == x && ev[i].type == 1) {
			int id = ev[i].id;
			if (!used[id]) {
				used[id] = true;
				cnt++;
			}
			i++;
		}

		max_cnt = max(max_cnt, cnt);
		if (offset + max_cnt >= k)
			return offset + max_cnt;

		while (i < 2 * m && ev[i].x == x) {
			int id = ev[i].id;
			if (used[id]) {
				used[id] = false;
				cnt--;
			}
			i++;
		}
	}

	return offset + max_cnt;
}

void solve()
{
	int n, k;
	cin >> n >> k;
	vector<P> a(n);
	for (int i = 0; i < n; i++) {
		int x, y;
		cin >> x >> y;
		a[i] = P(x, y);
	}
	double l = 0, r = 2e5 + 7;
	for (int turn = 0; turn < 40; turn++) {
		double mid = (l + r) / 2.;
		if (count(mid, k, a) >= k)
			r = mid;
		else
			l = mid;
	}
	cout << fixed << setprecision(10) << l << '\n';
}

signed main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);

	solve();
}
