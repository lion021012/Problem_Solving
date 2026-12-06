#include <bits/stdc++.h>
using namespace std;

int calc(int last, int now, const vector<pair<int, int>>& L) {
	return abs(L[now].first - L[last].first) + abs(L[now].second - L[last].second);
}

int main() {
	cin.tie(0);
	ios_base::sync_with_stdio(0);

	int N, W;
	cin >> N >> W;

	vector<pair<int, int>>L(W + 1);
	for (int i = 1;i <= W;i++) cin >> L[i].first >> L[i].second;

	// DP의 값이 해당 상황까지 도달하기 위한 이동 거리 값이 될거임
	// DP의 값을 결정짓는 요소가 DP의 인덱스 값이 될거임
	// DP의 값을 결정짓는 요소로는 몇 번째 사건까지 해결했는지, 현재 경찰차의 위치가 어디인지
	// -> DP의 인덱스를 경찰차 1,2가 해결한 마지막 사건으로 설정

	vector<vector<int>>DP(W + 1, vector<int>(W + 1, 987654321));
	DP[0][0] = 0;

	DP[1][0] = L[1].first + L[1].second - 2;
	DP[0][1] = 2 * N - L[1].first - L[1].second;

	vector<vector<pair<int, int>>>trace(W + 1, vector<pair<int, int>>(W + 1));

	for (int i = 2;i <= W;i++) {
		// 현재 해결할 사건
		for (int j = 0;j < i - 1;j++) {
			// 여태까지 해결한 사건의 분배
			// 누구는 직전에 반드시 i-1을 해결했고, 나머지 하나는 마지막에 j 해결함


			// car1이 직전에 i-1 해결

			// car1이 i 해결 예정
			int v = DP[i - 1][j] + calc(i - 1, i, L);
			if (DP[i][j] > v) {
				DP[i][j] = v;
				trace[i][j] = { i - 1, j };
			}

			// car2가 i 해결 예정
			v = DP[i - 1][j] + (j == 0 ? 2 * N - L[i].first - L[i].second : calc(j, i, L));
			if (DP[i - 1][i] > v) {
				DP[i - 1][i] = v;
				trace[i - 1][i] = { i - 1,j };
			}


			// car2가 직전에 i-1 해결

			// car1이 i 해결 예정
			v = DP[j][i - 1] + (j == 0 ? L[i].first + L[i].second - 2 : calc(j, i, L));
			if (DP[i][i - 1] > v) {
				DP[i][i - 1] = v;
				trace[i][i - 1] = { j,i - 1 };
			}

			// car2가 i 해결 예정
			v = DP[j][i - 1] + calc(i - 1, i, L);
			if (DP[j][i] > v) {
				DP[j][i] = v;
				trace[j][i] = { j,i - 1 };
			}
		}
	}

	int res = 987654321;
	pair<int, int>now;

	for (int i = 0;i < W;i++) {
		if (res > DP[i][W]) {
			res = DP[i][W];
			now = { i, W };
		}
		if (res > DP[W][i]) {
			res = DP[W][i];
			now = { W, i };
		}
	}

	vector<int>ans;

	while (now.first != 0 || now.second != 0) {
		if (now.first > now.second) ans.push_back(1);
		else ans.push_back(2);

		now = trace[now.first][now.second];
	}

	reverse(ans.begin(), ans.end());

	cout << res << '\n';
	for (int v : ans) cout << v << '\n';
}
//https://acmicpc.net/problem/2618