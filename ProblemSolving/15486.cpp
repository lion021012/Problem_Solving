#include <bits/stdc++.h>
using namespace std;

int main() {
	cin.tie(0);
	ios_base::sync_with_stdio(0);

	int N;
	cin >> N;

	vector<pair<int, int>>L(N);

	for (int i = 0;i < N;i++) cin >> L[i].first >> L[i].second;

	vector<int>DP(N+1);
	// i번째 날까지 가질 수 있는 최대 이익

	priority_queue < vector<int>, vector<vector<int>>,
		decltype([](const vector<int>& a, const vector<int>& b) {
		if (a[0] == b[0]) return a[2] < b[2];
		return a[0] > b[0];
			}) > pq;

	for (int i = 0;i < N;i++) {
		pq.push({ i + L[i].first, L[i].first, L[i].second });
	}

	for (int i = 1;i <= N;i++) {
		if (i < pq.top()[0]) {
			DP[i] = DP[i - 1];
		}
		else {
			while (!pq.empty() && i == pq.top()[0]) {
				vector<int>now = pq.top();
				pq.pop();

				DP[i] = max({ DP[i], DP[i - now[1]] + now[2], DP[i - 1] });
			}
		}
	}

	cout << DP[N];
}
//https://acmicpc.net/problem/15486