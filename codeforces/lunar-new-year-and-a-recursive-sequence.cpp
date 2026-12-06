#include <bits/stdc++.h>

using namespace std;

#define int long long
#define Matrix vector<vector<int> >

const int MOD = 998244353;
const int MOD_EXP = MOD - 1;

int add(int x, int y, int m)
{
	x += y;
	if (x >= m)
		x -= m;
	return x;
}
int sub(int x, int y, int m)
{
	x -= y;
	if (x < 0)
		x += m;
	return x;
}
int powmod(int x, int e, int m)
{
	int r = 1;
	while (e) {
		if (e & 1)
			r = r * x % m;
		x = x * x % m;
		e >>= 1;
	}
	return r;
}

Matrix multiply(const Matrix &a, const Matrix &b)
{
	int n = a.size();
	Matrix res(n, vector<int>(n, 0));
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			for (int k = 0; k < n; k++) {
				res[i][j] = add(res[i][j], a[i][k] * b[k][j] % MOD_EXP, MOD_EXP);
			}
		}
	}
	return res;
}
Matrix pow(Matrix a, int e)
{
	int n = a.size();
	Matrix res(n, vector<int>(n, 0));
	for (int i = 0; i < n; i++)
		res[i][i] = 1;

	while (e) {
		if (e & 1)
			res = multiply(res, a);
		a = multiply(a, a);
		e >>= 1;
	}
	return res;
}
int find_generator(int p)
{
	if (p == 2)
		return 1;
	vector<int> fact;
	int phi = p - 1;
	int tmp = phi;
	for (int i = 2; i * i <= tmp; i++) {
		if (tmp % i != 0)
			continue;
		while (tmp * i == 0)
			tmp /= i;
		fact.push_back(i);
	}
	for (int res = 2; res <= p; ++res) {
		bool ok = true;
		for (int factor : fact)
			if (powmod(res, phi / factor, p) == 1) {
				ok = false;
				break;
			}
		if (ok)
			return res;
	}
	return -1;
}
int discrete_log(int a, int b, int m)
{
	a = (a % m + m) % m;
	b = (b % m + m) % m;
	int n = sqrt(m) + 1, an = 1;
	for (int i = 0; i < n; ++i)
		an = an * a % m;
	unordered_map<int, int> vals;
	vals.reserve(n + 1);
	for (int q = 0, cur = b; q <= n; ++q, cur = cur * a % m)
		vals[cur] = q;
	for (int p = 1, cur = 1; p <= n; ++p) {
		cur = cur * an % m;
		if (auto it = vals.find(cur); it != vals.end())
			return n * p - it->second;
	}
	return -1;
}
int discrete_root(int n, int k, int a)
{
	a = (a % n + n) % n;
	if (a == 0)
		return k ? 0 : -1;
	int g = find_generator(n);
	if (g == -1)
		return -1;
	int base = powmod(g, k, n);
	int log = discrete_log(base, a, n);
	if (log == -1)
		return -1;
	int phi = n - 1;
	int delta = phi / __gcd(k, phi);

	int cur_y = log % delta;
	if (cur_y >= phi)
		return -1;
	return powmod(g, cur_y, n);
}

void solve()
{
	int k;
	cin >> k;
	vector<int> b(k);
	for (int i = 0; i < k; i++)
		cin >> b[i];
	int n, fn;
	cin >> n >> fn;

	Matrix a(k, vector<int>(k, 0));
	for (int j = 0; j < k; j++)
		a[0][j] = b[j] % MOD_EXP;
	for (int i = 1; i < k; i++)
		a[i][i - 1] = 1;
	a = pow(a, n - k);
	auto res = discrete_root(MOD, a[0][0], fn);
	cout << res << '\n';
}

signed main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);

	solve();
}
