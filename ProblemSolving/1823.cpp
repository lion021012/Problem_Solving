#include <bits/stdc++.h>
using namespace std;

int main() {
	cin.tie(0);
	ios_base::sync_with_stdio(0);

	int N;
	cin >> N;

	vector<int>L(N);
	for (int i = 0;i < N;i++) cin >> L[i];

	vector<vector<int>>DP(N, vector<int>(N));
	// DP[i][j]: i부터 j까지 벼가 남아있을 때 얻을 수 있는 최대 이득

	for (int len = 1;len <= N;len++) {
		for (int i = 0;i + len <= N;i++) {
			int j = i + len - 1;

			if (i == j) DP[i][i] = L[i] * N;
			else {
				DP[i][j] = max(DP[i][j - 1] + L[j] * (N - len + 1), DP[i + 1][j] + L[i] * (N - len + 1));
			}
		}
	}

	cout << DP[0][N - 1];
}
//https://acmicpc.net/problem/1823