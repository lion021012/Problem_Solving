#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int N;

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

	cin >> N;
	vector<pair<int, int>>L(N);
	for (int i = 0;i < N;i++) cin >> L[i].first >> L[i].second;

	sort(L.begin(), L.end(), [](const pair<int, int>& a, const pair<int, int>& b) {
		if (a.first == b.first) return a.second < b.second;
		return a.first < b.first;
	});

	vector<pair<int, int>>target;
	int large = 0;

	for (int i = N - 1;i >= 0;i--) {
		if (L[i].second > large) {
			target.push_back(L[i]);
			large = L[i].second;
		}
	}

	sort(target.begin(), target.end(), [](const pair<int, int>& a, const pair<int, int>& b) {
		if (a.first == b.first) return a.second < b.second;
		return a.first < b.first;
	});

	vector<ll>DP(target.size());

	deque<line>dq;
	dq.push_back(line(target[0].second, 0));

	for (int i = 0;i < target.size();i++) {
		while (dq.size() >= 2 && dq[0].calc(target[i].first) >= dq[1].calc(target[i].first)) dq.pop_front();

		DP[i] = dq.front().calc(target[i].first);

		if (i != target.size() - 1)	{
			line now(target[i + 1].second, DP[i]);
			while (dq.size() >= 2 && check(dq[dq.size() - 2], dq[dq.size() - 1], now)) dq.pop_back();
			dq.push_back(now);
		}
	}

	cout << DP[target.size() - 1];
}
//https://acmicpc.net/problem/6171