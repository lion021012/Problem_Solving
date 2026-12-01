#include <bits/stdc++.h>
using namespace std;

int main() {
	cin.tie(0);
	ios_base::sync_with_stdio(0);

	// i번째 회의를 진행했다면, 그 다음으로 진행할 회의는
	// i+2, i+3, 둘중 하나는 반드시 진행
	// DP[i] = max(DP[i-2], DP[i-3]) + L[i]

	int N;
	cin >> N;

	vector<int>L(N);

	for (int i = 0;i < N;i++) cin >> L[i] >> L[i] >> L[i];

	if (N == 1) {
		cout << L[0]; return 0;
	}
	if (N == 2) {
		cout << max(L[0], L[1]); return 0;
	}

	// DP[i] -> i번째 회의를 반드시 진행한다는 가정에서 최댓값
	vector<int>DP(N);

	DP[0] = L[0];
	DP[1] = L[1];
	DP[2] = L[0] + L[2];

	int res = -1;

	res = max({ res, DP[0], DP[1], DP[2] });

	for (int i = 3;i < N;i++) {
		DP[i] = max(DP[i - 2], DP[i - 3]) + L[i];
		res = max(res, DP[i]);
	}

	cout << res;
}
//https://acmicpc.net/problem/19622