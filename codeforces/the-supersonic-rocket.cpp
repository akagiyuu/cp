#include <bits/stdc++.h>
#include <cmath>

using namespace std;

#define int long long
#define double long double

const double PI = acos(-1);

typedef complex<int> P;
typedef vector<P> G;
namespace std
{
bool operator<(const P &a, const P &b)
{
	return real(a) != real(b) ? real(a) < real(b) : imag(a) < imag(b);
}
}
double cross(const P &a, const P &b)
{
	return imag(conj(a) * b);
}
double dot(const P &a, const P &b)
{
	return real(conj(a) * b);
}

G convex_hull(G ps)
{
	if (ps.size() <= 1)
		return ps;
	sort(ps.begin(), ps.end());
	G a;
	for (auto &p : ps)
		if (a.empty() || abs(a.back() - p) > 0)
			a.push_back(p);
	if (a.size() <= 1)
		return a;
	G h;
	for (auto p : a) {
		while (h.size() > 1 && cross(h.back() - h[h.size() - 2], p - h.back()) <= 0)
			h.pop_back();
		h.push_back(p);
	}
	size_t t = h.size() + 1;
	for (int i = (int)a.size() - 2; i >= 0; --i) {
		while (h.size() >= t && cross(h.back() - h[h.size() - 2], a[i] - h.back()) <= 0)
			h.pop_back();
		h.push_back(a[i]);
	}
	h.pop_back();
	return h;
}
int sq_dist(const P &a, const P &b)
{
	int dx = a.real() - b.real();
	int dy = a.imag() - b.imag();
	return dx * dx + dy * dy;
}

bool solve()
{
	int n, m;
	cin >> n >> m;
	G a(n), b(m);
	for (int i = 0; i < n; i++) {
		int x, y;
		cin >> x >> y;
		a[i] = P(x, y);
	}
	for (int i = 0; i < m; i++) {
		int x, y;
		cin >> x >> y;
		b[i] = P(x, y);
	}

	a = convex_hull(a);
	b = convex_hull(b);
	if (a.size() != b.size())
		return false;
	n = a.size();
	vector<int> da(n), db(n);
	vector<int> dot_a(n), dot_b(n);
	vector<int> cross_a(n), cross_b(n);
	for (int i = 0; i < n; i++) {
		int j = (i + 1) % n;
		int k = (i + 2) % n;
		da[i] = sq_dist(a[i], a[j]);
		dot_a[i] = dot(a[j] - a[i], a[k] - a[i]);
		cross_a[i] = cross(a[j] - a[i], a[k] - a[i]);
	}
	for (int i = 0; i < n; i++) {
		int j = (i + 1) % n;
		int k = (i + 2) % n;
		db[i] = sq_dist(b[i], b[j]);
		dot_b[i] = dot(b[j] - b[i], b[k] - b[i]);
		cross_b[i] = cross(b[j] - b[i], b[k] - b[i]);
	}
	for (int j = 0; j < n; j++) {
		bool ok = true;

		for (int i = 0; i < n; i++) {
			if (da[(i + j) % n] != db[i] || dot_a[(i + j) % n] != dot_b[i] ||
			    cross_a[(i + j) % n] != cross_b[i]) {
				ok = false;
				break;
			}
		}

		if (ok)
			return true;
	}

	return false;
}

signed main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);

	if (solve())
		cout << "YES\n";
	else
		cout << "NO\n";
}
