#include <bits/stdc++.h>

using namespace std;

#define int long long

const int N = 6;
const char COLORS[N] = { 'r', 'o', 'y', 'g', 'b', 'v' };

int encode(char c)
{
	return find(COLORS, COLORS + N, c) - COLORS;
}

void solve()
{
	string r;
	cin >> r;

	int i = 0;
	for (auto c : r) {
		int j = encode(c);
		if (j > (i % N))
			i = i / N * N + j;
		else
			i = i / N * N + N + j;
	}
	cout << i << '\n';
}

signed main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);

	solve();
}
