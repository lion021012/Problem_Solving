#include <bits/stdc++.h>
using namespace std;

int main() {
	cin.tie(0);
	ios_base::sync_with_stdio(0);

	int T;
	cin >> T;

	while (T--) {
		int N;
		cin >> N;

		vector<int>L(N);

		int s = 0;

		for (int i = 0;i < N;i++) {
			cin >> L[i];
			s += L[i];
		}

		vector<vector<int>>DP(N, vector<int>(N));

		for (int len = 1; len <= N;len++) {
			for (int i = 0;i + len <= N;i++) {
				int j = i + len - 1;
				if ((N - len) % 2 == 0) {
					// 현재 가져간 카드가 짝수개, 근우 차례
					if (i == j) DP[i][j] = L[i];
					else {
						DP[i][j] = max(DP[i][j - 1] + L[j], DP[i + 1][j] + L[i]);
					}
				}
				else {
					if (i == j) DP[i][j] = 0;
					else {
						DP[i][j] = min(DP[i][j - 1], DP[i + 1][j]);
					}
				}
			}
		}

		cout << DP[0][N - 1] << '\n';
	}
}
//https://acmicpc.net/problem/11062