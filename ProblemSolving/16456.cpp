#include <bits/stdc++.h>
using namespace std;

int mod = 1000000009;
int N;

int solve(int index1, int index2, vector<vector<int>>& DP) {
	if (index1 < 0 || index1 >= N) return 0;
	if (DP[index1][index2] != -1) return DP[index1][index2];

	if (index2 == 0) {
		return DP[index1][0] = (
			1LL * solve(index1 - 2, 1, DP)
			+ solve(index1 - 2, 3, DP)
			) % mod;
	}
	else if (index2 == 1) {
		return DP[index1][1] = (
			1LL * solve(index1 - 1, 1, DP)
			+ solve(index1 - 1, 3, DP)
			) % mod;
	}
	else if (index2 == 2) {
		return DP[index1][2] = solve(index1 + 1, 0, DP);
	}
	else {
		return DP[index1][3] = solve(index1 - 2, 2, DP);
	}
}

int main() {
	cin.tie(0);
	ios_base::sync_with_stdio(0);

	cin >> N;

	vector<vector<int>>DP(N, vector<int>(4, -1));
	DP[0][1] = 1;

	cout << (
		1LL * solve(N - 1, 1, DP)
		+ solve(N - 1, 3, DP)
		+ solve(N - 2, 2, DP)
		) % mod;
}
//https://acmicpc.net/problem/16456