#include <bits/stdc++.h>

using namespace std;

#define int long long

struct XorBasis {
	static const int B = 62;
	long long b[B]{};
	int sz = 0;
	bool insert(long long x)
	{
		for (int i = B - 1; i >= 0; --i)
			if ((x >> i) & 1) {
				if (!b[i]) {
					b[i] = x;
					++sz;
					return true;
				}
				x ^= b[i];
			}
		return false;
	}
};

void solve()
{
	int n;
	cin >> n;
	XorBasis b;
	int s = 0;
	for (int i = 0; i < n; i++) {
		int x;
		cin >> x;
		s ^= x;
		b.insert(x);
	}
	if (s == 0)
		cout << -1 << '\n';
	else
		cout << b.sz << '\n';
}

signed main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);

	solve();
}
