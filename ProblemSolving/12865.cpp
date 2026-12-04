#include <bits/stdc++.h>
using namespace std;

int main() {
	cin.tie(0);
	ios_base::sync_with_stdio(0);

	int N, K;
	cin >> N >> K;

	vector<pair<int, int>>L(N);

	for (int i = 0;i < N;i++) cin >> L[i].first >> L[i].second;
	// 무게, 가치

	vector<vector<int>>DP(N, vector<int>(K + 1));
	// DP[i][j]: i번째 물건까지 봤을 때 j만큼의 무게를 사용했을 때 담을 수 있는 최대 가치
	
	for(int i = 0;i<N;i++) if (L[i].first <= K) DP[i][L[i].first] = L[i].second;

	for (int i = 1;i < N;i++) {
		for (int w = 0; w <= K;w++) {
			if (DP[i - 1][w] != 0) {
				if (w + L[i].first <= K) DP[i][w + L[i].first] = max(DP[i][w + L[i].first], DP[i - 1][w] + L[i].second);
				DP[i][w] = max(DP[i][w], DP[i - 1][w]);
			}
		}
	}

	int res = 0;

	for (int i = K;i >= 0;i--) {
		res = max(res, DP[N - 1][i]);
	}

	cout << res;
}
//https://acmicpc.net/problem/12865