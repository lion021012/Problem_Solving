#include <bits/stdc++.h>
using namespace std;

int M = pow(2, 31) - 1;

int main() {
	cin.tie(0);
	ios_base::sync_with_stdio(0);

	int T;
	cin >> T;

	vector<int>L = { 1, 2 };

	for (int i = 2;L[L.size() - 1] + i >= 0;i++) {
		L.push_back(L[L.size() - 1] + i);
		L.push_back(L[L.size() - 1] + i);
	}

	L.push_back(M);

while (T--) {
		int x, y;
		cin >> x >> y;

		int range = y - x;

		for (int i = 0;i < L.size();i++) {
			if (L[i] >= range) {
				cout << i + 1 << '\n';
				break;
			}
		}
	}
}
//https://acmicpc.net/problem/1011