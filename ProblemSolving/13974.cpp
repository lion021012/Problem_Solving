#include <bits/stdc++.h>
using namespace std;

int K;

void solve(int len, int l, int r, vector<vector<int>>& opt, vector<vector<int>>& DP, const vector<int>& prefix) {
	int best = -1;
	for (int k = opt[l][r - 1];k <= min(r - 1, opt[l + 1][r]);k++) {
		if (DP[l][r] > DP[l][k] + DP[k + 1][r] + prefix[r + 1] - prefix[l]) {
			best = k;
			DP[l][r] = DP[l][k] + DP[k + 1][r] + prefix[r + 1] - prefix[l];
		}
	}
	opt[l][r] = best;
}

int main() {
	cin.tie(0);
	ios_base::sync_with_stdio(0);

	int T;
	cin >> T;

	while (T--) {

		cin >> K;
		vector<int>L(K);

		for (int i = 0;i < K;i++) cin >> L[i];

		vector<vector<int>>DP(K, vector<int>(K, 987654321));
		vector<vector<int>>opt(K, vector<int>(K));
		vector<int>prefix(K + 1);
		for (int i = 0;i < K;i++) {
			prefix[i + 1] = prefix[i] + L[i];
		}

		for (int len = 1; len <= K;len++) {
			for (int i = 0;i + len <= K;i++) {
				int j = i + len - 1;

				if (len == 1) {
					DP[i][j] = 0;
					opt[i][j] = i;
					continue;
				}

				solve(len, i, j, opt, DP, prefix);
			}
		}

		cout << DP[0][K - 1] << '\n';
	}
}
//https://acmicpc.net/problem/13974