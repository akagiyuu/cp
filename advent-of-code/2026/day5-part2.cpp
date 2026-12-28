#include <bits/stdc++.h>

using namespace std;

#define int long long
#define Button tuple<Operator, int, int>

const int N = 10000;

enum Operator {
	Append,
	Multiply,
	Divide,
	Change,
	ConvertBase,
};

Button parse(string &s)
{
	if (s[1] == 'o')
		return { ConvertBase, 8, -1 };
	if (s[1] == 'b')
		return { Divide, 10, -1 };
	if (s.size() == 3)
		return { Append, s[1] - '0', -1 };
	if (s[1] == '*')
		return { Multiply, atoi(s.substr(2, s.size() - 3).c_str()), -1 };
	if (s[1] == '/')
		return { Divide, atoi(s.substr(2, s.size() - 3).c_str()), -1 };
	return { Change, s[1] - '0', s[4] - '0' };
}

int apply(int n, Operator op, int x, int y)
{
	if (op == Append)
		return n * 10 + x;
	if (op == Multiply)
		return n * x;
	if (op == Divide)
		return n / x;
	if (op == ConvertBase) {
		int r = 0;
		int p = 1;
		while (n) {
			r += p * (n % x);
			n /= x;
			p *= 10;
		}
		return r;
	}

	if (n == 0 && x == 0)
		return y;
	int r = 0;
	int p = 1;
	while (n) {
		int d = n % 10;
		if (d == x)
			d = y;
		r += p * d;
		n /= 10;
		p *= 10;
	}
	return r;
}

void solve()
{
	string s;
	vector<Button> bs;
	while (cin >> s)
		bs.push_back(parse(s));

	vector<bool> visited(N, false);
	vector<int> possible;
	possible.push_back(0);
	while (!possible.empty()) {
		int n = possible.back();
		possible.pop_back();

		for (auto [op, x, y] : bs) {
			int m = apply(n, op, x, y);
			if (m < N && !visited[m]) {
				possible.push_back(m);
				visited[m] = true;
			}
		}
	}

	int res = 0;
	for (int i = 0; i < N; i++)
		res += visited[i] ? i : 0;
	cout << res << '\n';
}

signed main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);

	solve();
}
