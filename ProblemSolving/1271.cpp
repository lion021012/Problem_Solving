#include <bits/stdc++.h>
using namespace std;

int main() {
	cin.tie(0);
	ios_base::sync_with_stdio(0);

	long long N, M;
	cin >> N >> M;

	long long diff = abs(N - M);

	cout << diff;
}
//https://acmicpc.net/problem/2420