#include <bits/stdc++.h>
using namespace std;

int main() {
	cin.tie(0);
	ios_base::sync_with_stdio(0);

	int N, M;
	cin >> N >> M;

	vector<pair<int, int>>L(N);
	// 메모리, 비용

	int s = 0;

	for (int i = 0;i < N;i++) cin >> L[i].first;
	for (int i = 0;i < N;i++) {
		cin >> L[i].second;
		s += L[i].second;
	}

	vector<int>DP(s + 1, -1);
	// DP[비용] = 해당 비용으로 확보 가능한 최대 메모리

	DP[0] = 0;

	for (int i = 0;i < N;i++) {
		for (int j = s;j - L[i].second >= 0;j--) {
			if (DP[j - L[i].second] != -1) DP[j] = max(DP[j], DP[j - L[i].second] + L[i].first);
		}
	}

	for (int i = 0;i <= s;i++) {
		if (DP[i] >= M) {
			cout << i;
			return 0;
		}
	}
}
//https://acmicpc.net/problem/7579