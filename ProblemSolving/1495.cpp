#include <bits/stdc++.h>
using namespace std;

int N, S, M;

int main() {
	cin.tie(0);
	ios_base::sync_with_stdio(0);

	cin >> N >> S >> M;

	vector<vector<int>>DP(N + 1, vector<int>(M + 1, -1));
	vector<int>L(N);

	for (int i = 0;i < N;i++) cin >> L[i];

	DP[0][S] = 1;

	for (int i = 0;i < N;i++) {
		bool flag = false;

		for (int j = 0;j < M + 1;j++) {
			if (DP[i][j] == 1) {
				if (0 <= j + L[i] && j + L[i] <= M) {
					DP[i + 1][L[i] + j] = 1;
					flag = true;
				}
				if (0 <= j - L[i] && j - L[i] <= M) {
					DP[i + 1][j - L[i]] = 1;
					flag = true;
				}
			}
		}

		if (!flag) {
			cout << -1;
			return 0;
		}
	}

	for (int i = M;i >= 0;i--) {
		if (DP[N][i] == 1) {
			cout << i;
			return 0;
		}
	}
}
//https://acmicpc.net/problem/1495