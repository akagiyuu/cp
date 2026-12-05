#include <bits/stdc++.h>

using namespace std;

#define int long long
#define double long double

void solve()
{
	int n;
	cin >> n;
	vector<double> p(n + 3, 0);
	for (int i = 1; i <= n; i++)
		cin >> p[i];

	vector<double> E(n + 2, 0);
	double pref = 0;
	double f = 0, g = 0;
	for (int i = 1; i <= n + 1; i++) {
		// double prob = 1.L - p[i];
		// for (int j = i - 1; j >= 0; j--) {
		// 	E[i] += prob * (double)(i - j - 1) * (double)(i - j - 1) * (1.L - p[j]);
		// 	prob *= p[j];
		// }
		E[i] += (1.L - p[i]) * f;
		E[i] += (1.L - p[i]) * pref;

		f = (double)(2 * i - 1) * p[i] + p[i] * f - 2 * g;
		g = p[i + 1] * (1.L - p[i]) * i + p[i + 1] * g;
		pref = p[i] * pref + E[i];
	}
	cout << fixed << setprecision(10) << E[n + 1] << '\n';
}

signed main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);

	solve();
}
