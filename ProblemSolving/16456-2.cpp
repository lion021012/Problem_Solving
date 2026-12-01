#include <bits/stdc++.h>
using namespace std;

int mod = 1000000009;

int main() {
	cin.tie(0);
	ios_base::sync_with_stdio(0);

	int N;
	cin >> N;

	vector<int>DP(N);

	DP[0] = 1;
	DP[1] = 1;
	DP[2] = 2;
	DP[3] = 3;

	for (int i = 4;i < N;i++) {
		DP[i] = (1LL * DP[i - 1] + DP[i - 3]) % mod;
	}

	cout << DP[N - 1];
}
//https://acmicpc.net/problem/16456