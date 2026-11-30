#include <bits/stdc++.h>
using namespace std;

int main() {
	cin.tie(0);
	ios_base::sync_with_stdio(0);

	int N, M;
	cin >> N >> M;

	vector<vector<int>>grid(N, vector<int>(M));
	vector<vector<int>>DP(N, vector<int>(M));

	for (int i = 0;i < N;i++) {
		for (int j = 0;j < M;j++) {
			cin >> grid[i][j];
		}
	}

	for (int i = 0;i < N;i++) {
		for (int j = 0;j < M;j++) {
			if (i == 0 && j == 0) {
				DP[0][0] = grid[0][0];
			}
			else if (i == 0) {
				DP[i][j] = DP[i][j - 1] + grid[i][j];
			}
			else if (j == 0) {
				DP[i][j] = DP[i - 1][j] + grid[i][j];
			}
			else {
				DP[i][j] = max(DP[i - 1][j], DP[i][j - 1]) + grid[i][j];
			}
		}
	}

	cout << DP[N - 1][M - 1];
}
//https://acmicpc.net/problem/14430