#include <bits/stdc++.h>
#include <cassert>

using namespace std;

#define int long long

const int N = 18;
const int primes[N] = { 2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59, 61 };
const int M = 64;

__int128 binpow(__int128 x, int e)
{
	__int128 r = 1;
	while (e) {
		if (e & 1)
			r = r * x;
		x = x * x;
		e >>= 1;
	}
	return r;
}
int iroot(int x, int p)
{
	if (x == 0 || x == 1)
		return x;
	int r = (int)floor(pow(x, 1. / (double)p));
	while (binpow(r + 1, p) <= x)
		r++;
	while (binpow(r, p) > x)
		r--;
	return r;
}

int recur(int i, int e, int l, int r)
{
	if (e >= M)
		return 0;

	int lp = max(1ll, iroot(l, e));
	int rp = iroot(r, e);
	int res = max(0ll, rp - lp);
	if (res == 0)
		return res;
	for (int j = i + 1; j < N; j++)
		res -= recur(j, e * primes[j], l, r);

	return res;
}

void solve()
{
	int l, r;
	cin >> l >> r;
	l--;
	int res = l == 0;
	for (int i = 0; i < N; i++)
		res += recur(i, primes[i], l, r);
	// for (int mask = 1; mask < (1ll << N); mask++) {
	// 	int e = 1;
	// 	bool ok = true;
	// 	for (int i = 0; i < N; i++) {
	// 		if ((mask >> i) & 1)
	// 			e *= primes[i];
	// 		if (e > M) {
	// 			ok = false;
	// 			break;
	// 		}
	// 	}
	// 	if (!ok)
	// 		continue;
	// }
	// for (int p = 2;; p++) {
	// 	int lp = iroot(l, p);
	// 	int rp = iroot(r, p);
	// 	cout << lp << ' ' << rp << endl;
	// 	int cur = max(0ll, rp - lp);
	// 	if (cur == 0)
	// 		break;
	// 	res += cur;
	// }
	cout << res << endl;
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
