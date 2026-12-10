#include <bits/stdc++.h>

using namespace std;

#define int long long

const int NBIT = 60;

int f(int x)
{
	int res = ((x + 1) / 2) % 2;
	for (int j = 1; j < NBIT; j++) {
		int scale = 1ll << j;
		int start = (x + 1) / scale;
		int dup = (x + 1) % scale;
		if (start % 2 == 1 && dup % 2 == 1)
			res |= scale;
	}
	return res;
}

void solve()
{
	int n;
	cin >> n;
	vector<int> x(n), m(n);
	for (int i = 0; i < n; i++)
		cin >> x[i] >> m[i];
	int res = 0;
	for (int i = 0; i < n; i++) {
		int cur = f(x[i] + m[i] - 1) ^ f(x[i] - 1);
		res ^= cur;
	}
	if (res != 0)
		cout << "tolik\n";
	else
		cout << "bolik\n";
}

signed main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);

	solve();
}
