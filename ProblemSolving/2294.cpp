#include <bits/stdc++.h>
using namespace std;

int main() {
	cin.tie(0);
	ios_base::sync_with_stdio(0);

	int N, K;
	cin >> N >> K;

	vector<int>L(N);
	for (int i = 0;i < N;i++) cin >> L[i];

	vector<int>DP(K + 1,10001);
	// DP[금액] = 최소 동전 갯수

	DP[0] = 0;

	for (int i = 0;i < N;i++) {
		for (int j = L[i]; j <= K;j++) {
			if (DP[j - L[i]] != 10001) DP[j] = min(DP[j], DP[j - L[i]] + 1);
		}
	}

	if (DP[K] != 10001) cout << DP[K];
	else cout << -1;
}
//https://acmicpc.net/problem/2294