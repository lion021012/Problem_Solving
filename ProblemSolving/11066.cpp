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

		for (int i = 0;i < N;i++) cin >> L[i];

		vector<vector<int>>DP(N, vector<int>(N, 987654321));
		// DP[i][j]: i부터 j까지의 파일을 합칠 때 최솟값

		for (int cnt = 1;cnt <= N;cnt++) {
			for (int i = 0;i + cnt <= N;i++) {
				int j = i + cnt - 1;

				if (i == j) DP[i][j] = 0;
				else {
					int sum = 0;

					for (int index = i; index <= j; index++) sum += L[index];

					for (int k = 0;k < cnt - 1;k++) {
						int tempRes = DP[i][i + k] + DP[i + k + 1][j] + sum;

						DP[i][j] = min(DP[i][j], tempRes);
					}
				}
			}
		}

		cout << DP[0][N - 1] << '\n';
	}
}
//https://acmicpc.net/problem/11066