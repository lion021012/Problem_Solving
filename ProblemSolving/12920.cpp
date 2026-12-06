#pragma GCC optimize("O3")
#pragma GCC optimize("unroll-loops")
#pragma GCC optimize("Ofast")
#include <bits/stdc++.h>
using namespace std;

int main() {
	cin.tie(0);
	ios_base::sync_with_stdio(0);

	int N, M;
	cin >> N >> M;

	vector<vector<int>>L(N, { 0,0,0 });
	// 무게, 만족도, 개수

	for (int i = 0;i < N;i++) cin >> L[i][0] >> L[i][1] >> L[i][2];

	vector<vector<int>>BS;
	for (int i = 0;i < N;i++) {
		vector<int>now = L[i];
		int cnt = 1;
		while (cnt <= now[2]) {
			BS.push_back({ L[i][0] * cnt, L[i][1] * cnt });
			now[2] -= cnt;
			cnt *= 2;
		}

		BS.push_back({ L[i][0] * now[2], L[i][1] * now[2] });
	}

	vector<int>DP(M + 1, -1);
	// DP[무게] = 해당 무게로 담을 수 있는 최대가치

	DP[0] = 0;

	for (int i = 0;i < BS.size();i++) {
		for (int j = M - BS[i][0];j >= 0;j--) {
			if (DP[j] != -1) DP[j + BS[i][0]] = max(DP[j + BS[i][0]], DP[j] + BS[i][1]);
		}
	}

	int res = -1;
	for (int i = 0;i < M + 1;i++) res = max(res, DP[i]);

	cout << res;
}
//https://acmicpc.net/problem/12920