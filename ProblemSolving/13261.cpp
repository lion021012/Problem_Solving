#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll inf = 1LL << 62;

int L, G;
vector<int>v;
vector<vector<ll>>DP;
vector<ll>prefix;

void solve(int i, int l, int r, int optL, int optR) {
	if (l > r) return;

	int mid = (l + r) / 2;
	int best = -1;

	for (int k = optL;k <= min(mid, optR);k++) {
		if (DP[i][mid] > DP[i - 1][k - 1] + (mid - k + 1) * (prefix[mid] - prefix[k - 1])) {
			DP[i][mid] = DP[i - 1][k - 1] + (mid - k + 1) * (prefix[mid] - prefix[k - 1]);
			best = k;
		}
	}

	solve(i, l, mid - 1, optL, best);
	solve(i, mid + 1, r, best, optR);
}

int main() {
	cin.tie(0);
	ios_base::sync_with_stdio(0);

	cin >> L >> G;
	v.resize(L);
	for (int i = 0;i < L;i++) cin >> v[i];
	G = min(G, L);

	DP.assign(G, vector<ll>(L + 1, inf));

	prefix.resize(L + 1);
	for (int i = 0;i < L;i++) {
		prefix[i + 1] = prefix[i] + v[i];
	}

	for (int j = 1;j <= L;j++) {
		DP[0][j] = j * prefix[j];
	}

	for (int i = 1;i < G;i++) {
		solve(i, i + 1, L, i + 1, L);
	}

	cout << DP[G - 1][L];
}
//https://acmicpc.net/problem/13261