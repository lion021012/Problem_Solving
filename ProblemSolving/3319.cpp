#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int N;
ll maxV = 0;
vector<vector<pair<int, int>>>adjL;
vector<ll>S, V, D, DP;

struct line {
	ll a, b;

	line(ll x, ll y) {
		a = x;
		b = y;
	}

	line() {
		a = -1;
		b = -1;
	}

	ll calc(ll x) {
		return a * x + b;
	}
};

struct node {
	int left, right;
	line now;

	node(int a, int b, line temp) {
		left = a;
		right = b;
		now = temp;
	}
};

vector<node>seg;
vector<pair<int, node>>history;

void update(int index, ll l, ll r, line now) {
	ll mid = l + (r - l) / 2;
	line next;

	if (seg[index].now.calc(mid) < now.calc(mid)) next = now;
	else {
		next = seg[index].now;
		history.push_back({ index, seg[index] });
		seg[index].now = now;
	}
	if (l == r) return;

	if (next.a > seg[index].now.a) {
		// 왼쪽 자식
		if (seg[index].left != -1) {
			update(seg[index].left, l, mid, next);
		}
		else {
			history.push_back({ index, seg[index] });
			seg[index].left = seg.size();
			seg.push_back(node(-1, -1, next));
		}
	}
	else if (next.a < seg[index].now.a) {
		// 오른쪽 자식
		if (seg[index].right != -1) {
			update(seg[index].right, mid + 1, r, next);
		}
		else {
			history.push_back({ index, seg[index] });
			seg[index].right = seg.size();
			seg.push_back(node(-1, -1, next));
		}
	}
}

ll query(int index, ll l, ll r, ll x) {
	ll now = seg[index].now.calc(x);
	ll mid = l + (r - l) / 2;

	if (mid < x) {
		if (seg[index].right != -1) return min(now, query(seg[index].right, mid + 1, r, x));
		else return now;
	}
	else {
		if (seg[index].left != -1) return min(now, query(seg[index].left, l, mid, x));
		else return now;
	}
}

void rollback(int h, int s) {
	while (history.size() > h) {
		int target = history.back().first;
		node temp = history.back().second;
		seg[target] = temp;
		history.pop_back();
	}
	while (seg.size() > s) seg.pop_back();
}

void dfs(int now, int last) {
	int tempH = history.size();
	int tempS = seg.size();

	if (now != 0) {
		DP[now] = S[now] + D[now] * V[now] + query(0, 0, maxV, V[now]);

		update(0, 0, maxV, line(-D[now], DP[now]));
	}

	for (auto elem : adjL[now]) {
		int next = elem.first;
		int cost = elem.second;

		if (next == last) continue;

		D[next] = D[now] + cost;
		dfs(next, now);
	}

	rollback(tempH, tempS);
}

int main() {
	cin.tie(0);
	ios_base::sync_with_stdio(0);

	cin >> N;

	adjL.resize(N);
	S.resize(N);
	V.resize(N);
	D.resize(N);
	DP.resize(N);

	int a, b, c;
	for (int i = 0;i < N - 1;i++) {
		cin >> a >> b >> c;
		a--;
		b--;
		adjL[a].push_back({ b,c });
		adjL[b].push_back({ a,c });
	}
	for (int i = 1;i < N;i++) {
		cin >> S[i] >> V[i];
		maxV = max(maxV, V[i]);
	}

	seg.push_back(node(-1, -1, line(0, 0)));

	dfs(0, -1);

	for (int i = 1;i < N;i++) cout << DP[i] << " ";
}
//https://acmicpc.net/problem/3319