#include <bits/stdc++.h>
#include <cassert>

using namespace std;

#define int long long
#define ii pair<int, int>
#define fi first
#define se second

const double INF = 1e14;
const double EPS = 1e-8;

double solve()
{
	int n;
	cin >> n;
	vector<ii> a(n);
	for (int i = 0; i < n; i++)
		cin >> a[i].fi >> a[i].se;
	int sgn_y = a[0].se;
	for (int i = 1; i < n; i++) {
		if (sgn_y * a[i].se < 0)
			return -1;
		sgn_y = a[i].se;
	}
	auto check = [&](double r) {
		double left = -INF, right = INF;
		for (int i = 0; i < n; i++) {
			double x = a[i].fi;
			double y = abs(a[i].se);
			double tmp = y * (2 * r - y);
			if (tmp < 0)
				return false;
			tmp = sqrt(tmp);
			left = max(left, x - tmp);
			right = min(right, x + tmp);
		}
		return left <= right;
	};

	double l = 0, r = INF;
	for (int it = 0; it < 100; it++) {
		double mid = (l + r) / 2;
		if (check(mid))
			r = mid;
		else
			l = mid;
	}
	if (l == 0)
		return -1;
	return r;
}

signed main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);

	cout << fixed << setprecision(10) << solve() << '\n';
}
