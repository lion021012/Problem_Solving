#include <bits/stdc++.h>
using namespace std;

int main() {
	cin.tie(0);
	ios_base::sync_with_stdio(0);

	int N;
	cin >> N;

	vector<pair<int, int>>L(N);

	for (int i = 0;i < N;i++) cin >> L[i].first >> L[i].second;

	vector<int>DP(N + 1);

	for (int i = 0;i < N;i++) {
		DP[i + 1] = max(DP[i + 1], DP[i]);
		if (i + L[i].first <= N) DP[i + L[i].first] = max(DP[i + L[i].first], DP[i] + L[i].second);
	}

	cout << DP[N];
}
//https://acmicpc.net/problem/15486