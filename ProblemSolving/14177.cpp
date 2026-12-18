#include <bits/stdc++.h>
using namespace std;

int N, K;
vector<vector<int>>grid;
vector<vector<int>>prefix;
vector<vector<int>>DP;

int calc(int l, int r) {
	return (prefix[r][r] - prefix[r][l - 1] - prefix[l - 1][r] + prefix[l - 1][l - 1]) / 2;
}

void solve(int i, int l, int r, int optL, int optR) {
	if (l > r) return;

	int best = -1;
	int mid = (l + r) / 2;

	for (int k = optL;k <= min(optR, mid);k++) {
		if (DP[i][mid] > DP[i - 1][k - 1] + calc(k, mid)) {
			best = k;
			DP[i][mid] = DP[i - 1][k - 1] + calc(k, mid);
		}
	}

	solve(i, l, mid - 1, optL, best);
	solve(i, mid + 1, r, best, optR);
}

int main() {
	cin.tie(0);
	ios_base::sync_with_stdio(0);

	cin >> N >> K;

	grid.assign(N + 1, vector<int>(N + 1));
	for (int i = 1;i <= N;i++) {
		for (int j = 1;j <= N;j++) cin >> grid[i][j];
	}

	prefix.assign(N + 1, vector<int>(N + 1));
	// 직사각형 영역의 합
	for (int i = 1;i <= N;i++) {
		for (int j = 1;j <= N;j++) {
			prefix[i][j] = prefix[i][j - 1] + prefix[i - 1][j] + grid[i][j] - prefix[i - 1][j - 1];
		}
	}

	DP.assign(K + 1, vector<int>(N + 1, 987654321));
	// DP[i][j] = i개의 열차있고, 마지막 열차가 j번 까지 태운다

	for (int i = 1;i <= N;i++) {
		DP[1][i] = calc(1, i);
	}

	if (K == 1) {
		cout << DP[1][N];
		return 0;
	}

	for (int i = 2;i <= K;i++) {
		solve(i, i, N, i, N);
	}

	cout << DP[K][N];
}
//https://acmicpc.net/problem/14177