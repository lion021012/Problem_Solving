#include <bits/stdc++.h>
using namespace std;

int N, S, D;
vector<vector<int>>adjL;

void dfs(int now, int last, vector<int>& DP) {
	for (int next : adjL[now]) {
		if (next == last) continue;

		dfs(next, now, DP);

		DP[now] = max(DP[now], DP[next] + 1);
	}
}

int main() {
	cin.tie(0);
	ios_base::sync_with_stdio(0);

	cin >> N >> S >> D;
	S--;

	adjL.resize(N);

	for (int i = 0;i < N - 1;i++) {
		int a, b;
		cin >> a >> b;
		a--;
		b--;

		adjL[a].push_back(b);
		adjL[b].push_back(a);
	}

	vector<int>DP(N);

	dfs(S, -1, DP);

	int cnt = 0;
	for (int i = 0;i < N;i++) if (i != S && DP[i] >= D) cnt++;

	cout << 2 * cnt;
}
//https://acmicpc.net/problem/19542