#include <bits/stdc++.h>
using namespace std;

int solve(int i, int j, vector<vector<int>>& DP, const vector<vector<int>>& grid) {
	if (i < 0 || j < 0) return 0;
	if (DP[i][j] != -1) return DP[i][j];

	return DP[i][j] = max({ DP[i][j], solve(i - 1, j, DP, grid) + grid[i][j], solve(i, j - 1, DP, grid) + grid[i][j] });
}

int main() {
	cin.tie(0);
	ios_base::sync_with_stdio(0);

	int N, M;
	cin >> N >> M;

	vector<vector<int>>grid(N, vector<int>(M));
	vector<vector<int>>DP(N, vector<int>(M, -1));

	for (int i = 0;i < N;i++) {
		for (int j = 0;j < M;j++) {
			cin >> grid[i][j];
		}
	}

	cout << solve(N - 1, M - 1, DP, grid);
}
//https://acmicpc.net/problem/14430