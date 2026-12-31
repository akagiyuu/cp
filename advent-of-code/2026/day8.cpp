#include <bits/stdc++.h>
#include <cassert>

using namespace std;

#define int long long

int find_floor(int x, int n)
{
	for (int i = 1;; i++) {
		if (n + i * (i - 1) / 2 > x)
			return i - 1;
	}
	assert(false);
}

string get(int l, int r, const string s)
{
	if (l > r)
		return "";
	int n = s.size();
	if (l < n) {
		string res = s.substr(l, min(n - 1, r) - l + 1);
		if (r >= n)
			res += get(n, r, s);
		return res;
	}
	int i = find_floor(l, n);
	int j = find_floor(r, n);
	assert(i <= j);
	if (i == j) {
		int start = n + i * (i - 1) / 2;
		string res = get(2 * i - 2 - (r - start), 2 * i - 2 - (l - start), s);
		reverse(res.begin(), res.end());
		return res;
	}

	int start = n + i * (i - 1) / 2;
	string tmp = get(i - 1, 2 * i - 2 - (l - start), s);
	reverse(tmp.begin(), tmp.end());
	string res = tmp;
	for (int k = i + 1; k < j; k++) {
		tmp = get(k - 1, 2 * k - 2, s);
		reverse(tmp.begin(), tmp.end());
		res += tmp;
	}
	start = n + j * (j - 1) / 2;
	tmp = get(2 * j - 2 - (r - start), 2 * j - 2, s);
	reverse(tmp.begin(), tmp.end());
	res += tmp;
	return res;
}

void solve()
{
	string s;
	int start, length;
	cin >> s >> start >> length;
	start--;
	cout << get(start, start + length - 1, s) << '\n';
}

signed main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);

	solve();
}
