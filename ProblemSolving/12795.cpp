#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int Q;
ll m = 1LL << 62;
const ll S = 1000000000000LL;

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
	ll left = -1, right = -1;
	line now;

	node(ll a, ll b, line temp) {
		left = a;
		right = b;
		now.a = temp.a;
		now.b = temp.b;
	}
};

vector<node>seg;

void update(int index, ll l, ll r, line now) {
	if (l == r) return;

	ll mid = l + (r - l) / 2;
	line next;

	if (seg[index].now.calc(mid) < now.calc(mid)) {
		next = seg[index].now;
		seg[index].now = now;
	}
	else next = now;

	if (next.a < seg[index].now.a) {
		// left로 가기
		if (seg[index].left != -1) {
			update(seg[index].left, l, mid, next);
		}
		else {
			seg[index].left = seg.size();
			seg.push_back(node(-1, -1, next));
		}
	}
	else {
		// right로 가기
		if (seg[index].right != -1) {
			update(seg[index].right, mid + 1, r, next);
		}
		else {
			seg[index].right = seg.size();
			seg.push_back(node(-1,-1, next));
		}
	}
}

ll query(int index, ll l, ll r, ll x) {
	ll now = seg[index].now.calc(x);
	ll mid = l + (r - l) / 2;

	if (l == r) return now;

	if (x <= mid) {
		if (seg[index].left == -1) return now;
		return max(now, query(seg[index].left, l, mid, x));
	}
	else {
		if (seg[index].right == -1) return now;
		return max(now, query(seg[index].right, mid + 1, r, x));
	}
}

int main() {
	cin.tie(0);
	ios_base::sync_with_stdio(0);

	cin >> Q;

	ll a, b, c;
	cin >> a >> b >> c;
	seg.push_back(node(-1, -1, line(b, c)));

	for (int i = 1;i < Q;i++) {
		cin >> a;
		if (a == 1) {
			cin >> b >> c;
			update(0, -S, S, line(b, c));
		}
		else {
			cin >> b;
			cout << query(0, -S, S, b) << '\n';
		}
	}
}
//https://acmicpc.net/problem/12795