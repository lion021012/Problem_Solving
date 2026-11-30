#include <bits/stdc++.h>
using namespace std;

int solve(int h) {
	if (h == 1) return 0;

	int a = h / 2;
	int b = h - a;

	if (a == 1 && b == 1) return 1;

	return a * b + solve(a) + solve(b);
}

int main() {
	cin.tie(0);
	ios_base::sync_with_stdio(0);

	int H;
	cin >> H;

	cout << solve(H);
}
//https://acmicpc.net/problem/14606