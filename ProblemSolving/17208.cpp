#include <bits/stdc++.h>
using namespace std;

int main() {
	cin.tie(0);
	ios_base::sync_with_stdio(0);

	int N, M, K;
	cin >> N >> M >> K;

	vector<pair<int, int>>L(N);
	for (int i = 0;i < N;i++) cin >> L[i].first >> L[i].second;

	vector<vector<int>>DP(M + 1, vector<int>(K + 1, -1));
	DP[0][0] = 0;


	int res = 0;
	for (int i = 0;i < N;i++) {
		for (int a = M - L[i].first;a >= 0;a--) {
			for (int b = K - L[i].second; b >= 0;b--) {
				if (DP[a][b] != -1) {
					DP[a + L[i].first][b + L[i].second] = max(DP[a + L[i].first][b + L[i].second], DP[a][b] + 1);
					res = max(res, DP[a + L[i].first][b + L[i].second]);
				}
			}
		}
	}

	cout << res;
}
//https://acmicpc.net/problem/17208