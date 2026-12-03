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

	for (int len = 2;len <= N;len++) {
		for (int i = 0;i + len <= N;i++) {
			int j = i + len - 1;

			if (L[i] != L[j]) DP[i][j] = min(DP[i + 1][j], DP[i][j - 1]) + 1;
			else DP[i][j] = DP[i + 1][j - 1];
		}
	}

	cout << DP[0][N - 1];
}
//https://acmicpc.net/problem/1695