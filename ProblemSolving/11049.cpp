#include <bits/stdc++.h>
using namespace std;

int main() {
	cin.tie(0);
	ios_base::sync_with_stdio(0);

	int N;
	cin >> N;

	vector<pair<int, int>>L(N);
	for (int i = 0;i < N;i++) cin >> L[i].first >> L[i].second;

	vector<vector<int>>DP(N, vector<int>(N, pow(2,31) - 1));

	for (int cnt = 1;cnt <= N; cnt++) {
		for (int i = 0; i + cnt <= N; i++) {
			int j = i + cnt - 1;

			if (i == j) {
				DP[i][j] = 0;
				continue;
			}

			for (int k = 0; k < cnt - 1;k++) {
				DP[i][j] = min(DP[i][j], DP[i][i + k] + DP[i + k + 1][j] + L[i].first * L[i + k].second * L[j].second);
			}
		}
	}

	cout << DP[0][N - 1];
}
//https://acmicpc.net/problem/11049