#include <bits/stdc++.h>
using namespace std;

vector<int>d;
vector<vector<int>>adjL;
vector<int>parent;

void dfs(int now, int last) {
	parent[now] = last;

	for (int elem : adjL[now]) {
		if (elem == last) continue;
		dfs(elem, now);
	}

	d.push_back(now);
}

int main() {
	cin.tie(0);
	ios_base::sync_with_stdio(0);

	int N;
	cin >> N;

	vector<int>L(N);
	for (int i = 0;i < N;i++) cin >> L[i];
	adjL.resize(N);

	parent.resize(N);

	for (int i = 0;i < N - 1;i++) {
		int a, b;
		cin >> a >> b;
		a--;
		b--;

		adjL[a].push_back(b);
		adjL[b].push_back(a);
	}

	dfs(0, -1);

	vector<vector<int>>DP(N, vector<int>(2));
	// DP[i][0] = i번 정점 선택 안했을 때 서브트리의 최대 주민 수 합
	// DP[i][1] = i번 정점 선택 했을 때 서브트리의 최대 주민 수 합

	for (int now : d) {
		for (int next : adjL[now]) {
			if (next == parent[now]) continue;

			DP[now][0] += max(DP[next][0], DP[next][1]);
			DP[now][1] += DP[next][0];
		}

		DP[now][1] += L[now];
	}

	cout << max(DP[0][0], DP[0][1]);
}
//https://acmicpc.net/problem/1949