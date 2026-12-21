#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct line {
	ll a, b;

	line(ll x, ll y) {
		a = x;
		b = y;
	}

	ll calc(ll x) {
		return a * x + b;
	}
};

bool check(line x, line y, line z) {
	return (__int128)(y.b - x.b) * (y.a - z.a) >= (__int128)(z.b - y.b) * (x.a - y.a);
}

int main() {
	cin.tie(0);
	ios_base::sync_with_stdio(0);

	int N;
	cin >> N;

	ll a, b, c;
	cin >> a >> b >> c;

	vector<int>L(N);
	for (int i = 0;i < N;i++) cin >> L[i];

	vector<ll>prefix(N + 1);
	for (int i = 0;i < N;i++) prefix[i + 1] = prefix[i] + L[i];

	vector<ll>DP(N + 1);
	deque<line>dq;
	dq.push_back(line(0, 0));

	for (int i = 1;i <= N;i++) {
		while (dq.size() >= 2 && dq[0].calc(prefix[i]) <= dq[1].calc(prefix[i])) dq.pop_front();
		DP[i] = a * prefix[i] * prefix[i] + b * prefix[i] + c + dq.front().calc(prefix[i]);

		line now(-2 * a * prefix[i], DP[i] + a * prefix[i] * prefix[i] - b * prefix[i]);
		while (dq.size() >= 2 && check(dq[dq.size() - 2], dq[dq.size() - 1], now)) dq.pop_back();
		dq.push_back(now);
	}

	cout << DP[N];
}
//https://acmicpc.net/problem/4008