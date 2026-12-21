#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int N;
vector<ll>L1;
vector<ll>L2;
vector<ll>DP;

struct line {
	ll a, b;

	line(ll a1, ll a2) {
		a = a1;
		b = a2;
	}

	ll calc(ll x) {
		return a * x + b;
	}
};

bool check(line x, line y, line z) {
	return (__int128)(y.b - x.b) * (y.a - z.a) >= (__int128)(x.a - y.a) * (z.b - y.b);
}

int main() {
	cin.tie(0);
	ios_base::sync_with_stdio(0);

	cin >> N;
	L1.assign(N, 0);
	L2.assign(N, 0);

	for (int i = 0;i < N;i++) cin >> L1[i];
	for (int i = 0;i < N;i++) cin >> L2[i];

	DP.assign(N, 0);

	deque<line>dq;
	dq.push_back(line(L2[0], DP[0]));

	for (int i = 1;i < N;i++) {
		while (dq.size() >= 2 && dq[0].calc(L1[i]) >= dq[1].calc(L1[i])) dq.pop_front();

		DP[i] = dq.front().calc(L1[i]);

		line now(L2[i], DP[i]);

		while (dq.size() >= 2 && check(dq[dq.size() - 2], dq[dq.size() - 1], now)) dq.pop_back();

		dq.push_back(now);
	}

	cout << DP[N - 1];
}
//https://acmicpc.net/problem/13263