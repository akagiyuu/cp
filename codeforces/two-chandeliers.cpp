#include <bits/stdc++.h>
#include <cassert>

using namespace std;

#define int long long

const int MOD = 1000000007;

int ext_gcd(int a, int b, int &x, int &y)
{
	x = 1, y = 0;
	int x1 = 0, y1 = 1;
	while (b) {
		int q = a / b;
		tie(a, b) = make_pair(b, a - q * b);
		tie(x, x1) = make_pair(x1, x - q * x1);
		tie(y, y1) = make_pair(y1, y - q * y1);
	}
	return a;
}
int inverse(int x, int n)
{
	int x0, y0;
	int g = ext_gcd(x, n, x0, y0);
	assert(g == 1);
	x0 %= n;
	if (x0 < 0)
		x0 += n;
	return x0;
}

int solve()
{
	int n, m, k;
	cin >> n >> m >> k;

	int M = 2 * max(m, n);

	vector<int> a(n);
	vector<int> pos_a(M + 1, -1);
	for (int i = 0; i < n; i++) {
		cin >> a[i];
		pos_a[a[i]] = i;
	}
	vector<int> b(m);
	vector<int> pos_b(M + 1, -1);
	for (int i = 0; i < m; i++) {
		cin >> b[i];
		pos_b[b[i]] = i;
	}
	if (n > m) {
		swap(n, m);
		swap(a, b);
		swap(pos_a, pos_b);
	}

	int g = __gcd(n, m);
	int n0 = n / g;
	int m0 = m / g;
	int inv_n0 = inverse(n0, m0);
	vector<int> cnt(m0, n);
	for (int x = 1; x <= M; x++) {
		int i = pos_a[x];
		int j = pos_b[x];
		if (i == -1 || j == -1 || (i - j) % g != 0)
			continue;
		int t = (j - i) / g * inv_n0 % m0;
		if (t < 0)
			t += m0;
		cnt[t]--;
	}
	for (int t = 1; t < m0; t++)
		cnt[t] += cnt[t - 1];
	int res = (k / cnt[m0 - 1]) * n0 * m0 * g;
	k %= cnt[m0 - 1];
	if (k == 0) {
		k += cnt[m0 - 1];
		res -= n0 * m0 * g;
	}

	int t = 0;
	int prev = 0;
	for (; t < m0; t++) {
		if (prev < k && k <= cnt[t])
			break;
		prev = cnt[t];
	}
	res += t * n;
	k -= prev;

	for (int i = 0; i < n; i++) {
		int j = (i + t * n) % m;
		if (a[i] != b[j])
			k--;
		if (k == 0) {
			res += i + 1;
			return res;
		}
	}
	return res;
}

signed main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);

	cout << solve() << '\n';
}
