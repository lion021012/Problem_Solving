#include <bits/stdc++.h>
using namespace std;

int main() {
	cin.tie(0);
	ios_base::sync_with_stdio(0);

	string S;
	cin >> S;

	int N = S.size();

	vector<vector<int>>DP(N, vector<int>(N));


	for (int len = 2;len <= N;len ++) {
		for (int i = 0;i + len <= N;i++) {
			int j = i + len - 1;

			if (j - i == 1) {
				if (S[i] == 'a' && S[j] == 't') DP[i][j] = 2;
				else if (S[i] == 'g' && S[j] == 'c') DP[i][j] = 2;

				continue;
			}

			for (int k = 0; k < len - 1;k++) {
				DP[i][j] = max(DP[i][j], DP[i][i + k] + DP[i + k + 1][j]);
			}

			if (S[i] == 'a' && S[j] == 't') DP[i][j] = max(DP[i][j], 2 + DP[i + 1][j - 1]);
			else if (S[i] == 'g' && S[j] == 'c') DP[i][j] = max(DP[i][j], 2 + DP[i + 1][j - 1]);

		}
	}

	cout << DP[0][N - 1];
}
//https://acmicpc.net/problem/2306