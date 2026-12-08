#include <bits/stdc++.h>
using namespace std;

int mod = 1000000000;

int main() {
	cin.tie(0);
	ios_base::sync_with_stdio(0);

	int N;
	cin >> N;

	if (N < 10) {
		cout << 0;
		return 0;
	}

	vector<vector<vector<int>>>DP(N + 1, vector<vector<int>>(10, vector<int>(pow(2, 10))));
	// len, last, mask

	for (int i = 1;i < 10;i++) DP[1][i][1 << i] = 1;

	for (int len = 1;len < N;len++) {
		for (int last = 0;last < 10;last++) {
			for (int mask = 0;mask < (1 << 10);mask++) {
				if (last < 9) {
					DP[len + 1][last + 1][mask | (1 << (last + 1))]
						+= DP[len][last][mask];
					DP[len + 1][last + 1][mask | (1 << (last + 1))] %= mod;
				}
				if (last > 0) {
					DP[len + 1][last - 1][mask | (1 << (last - 1))]
						+= DP[len][last][mask];
					DP[len + 1][last - 1][mask | (1 << (last - 1))] %= mod;
				}
			}
		}
	}

	long long res = 0;
	for (int i = 0;i < 10;i++) {
		res += DP[N][i][(1 << 10) - 1];
		res %= mod;
	}

	cout << res;
}
//https://acmicpc.net/problem/1562