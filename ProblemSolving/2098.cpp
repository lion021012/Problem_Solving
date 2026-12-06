#include<bits/stdc++.h>
using namespace std;

int main() {
	cin.tie(0);
	ios_base::sync_with_stdio(0);

	int N;
	cin >> N;

	vector<vector<int>>grid(N, vector<int>(N));
	for (int i = 0;i < N;i++) for (int j = 0;j < N;j++) cin >> grid[i][j];

	/*
	브루트 포스로 처리할 시
	만약 도시가 4개라면
	시작도시 선택: N
	그 다음 도시 N-1개, 그 다음 N-2개...
	연산 횟수는 N x (N-1) x (N-2) x ... x 2 x 1

	DP를 적용시킨다면...
	현재 상태가 가질 수 있는 값
	지금 어디인지, 어떤 도시들을 지나쳐 왔는지, 지금까지 얼마 들었는지

	DP[현재도시][여태까지 방문한 도시(mask)] = 해당 상태가 되기 위한 최소비용
	*/

	vector<vector<int>>DP(N, vector<int>((1 << N), 987654321));
	DP[0][1] = 0;

	for (int mask = 1;mask < (1 << N); mask++) {
		for (int i = 0;i < N;i++) {
			if (DP[i][mask] == 987654321) continue;

			for (int j = 0;j < N;j++) {
				if (grid[i][j] != 0 && !(mask & (1 << j))) DP[j][mask | 1<<j] = min(DP[j][mask | 1 << j], DP[i][mask] + grid[i][j]);
			}
		}
	}

	int res = 987654321;

	for (int i = 0;i < N;i++) {
		if (grid[i][0] != 0) res = min(res, DP[i][(1 << N) - 1] + grid[i][0]);
	}

	cout << res;
}
//https://acmicpc.net/problem/2098