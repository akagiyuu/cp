#include <bits/stdc++.h>

using namespace std;

#define int long long

const int MOD = 1000000007;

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
	bool can(long long x) const
	{
		for (int i = B - 1; i >= 0; --i)
			if ((x >> i) & 1) {
				if (!b[i])
					return false;
				x ^= b[i];
			}
		return true;
	}
};

int powmod(int x, int e)
{
	int r = 1;
	while (e) {
		if (e & 1)
			r = r * x % MOD;
		x = x * x % MOD;
		e >>= 1;
	}
	return r;
}

void solve()
{
	int n, q;
	cin >> n >> q;
	vector<int> a(n);
	for (int i = 0; i < n; i++)
		cin >> a[i];
	XorBasis b;
	vector<XorBasis> bs(n);
	for (int i = 0; i < n; i++) {
		b.insert(a[i]);
		bs[i] = b;
	}
	while (q--) {
		int l, x;
		cin >> l >> x;
		if (bs[l - 1].can(x))
			cout << powmod(2, l - bs[l - 1].sz) << '\n';
		else
			cout << 0 << '\n';
	}
}

signed main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);

	solve();
}
