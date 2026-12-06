#include <bits/stdc++.h>
using namespace std;

int prefixS(int start, int end, const vector<int>& pre) {
	return pre[end] - pre[start - 1];
}

int main() {
	cin.tie(0);
	ios_base::sync_with_stdio(0);

	int N, M;
	cin >> N >> M;

	vector<int>L(N);
	for (int i = 0;i < N;i++) cin >> L[i];

	vector<int>prefixL(N + 1);
	prefixL[0] = 0;
	for (int i = 1;i <= N;i++) prefixL[i] = prefixL[i - 1] + L[i - 1];

	vector<vector<int>>DP(N + 1, vector<int>(M + 1,-987654321));

	for (int i = 0;i <= N;i++) DP[i][0] = 0;

	for (int i = 1;i <= N;i++) {
		for (int j = 1;j <= M;j++) {
			DP[i][j] = DP[i - 1][j];

			for (int k = 1;k <= i;k++) {
				if (DP[max(0, k - 2)][j - 1] != -987654321) {
					DP[i][j] = max(DP[i][j],
						DP[max(0, k - 2)][j - 1] + prefixS(k, i, prefixL));
				}
			}
		}
	}

	cout << DP[N][M];
}
//https://acmicpc.net/problem/2228