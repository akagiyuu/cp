#include <bits/stdc++.h>

using namespace std;

#define int long long

const double PI = acos(-1);

void solve()
{
	int n;
	cin >> n;
	int k = n / 2;

	double r = sqrt(1. / (2. - 2. * cos(PI / n)));
	double res = r * (sqrt(1. - cos((k + 1) * PI / n)) + sqrt(1. - cos(k * PI / n)));
	cout << fixed << setprecision(10) << res << '\n';
}

signed main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);

	int t;
	cin >> t;
	while (t--)
		solve();
}
