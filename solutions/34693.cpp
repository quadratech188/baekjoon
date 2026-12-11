#include "FastIO2.h"
#include <iostream>

void solve() {
	int k;
	Fast::cin >> k;

	if (k % 2 == 0) {
		std::cout << (k + 2) / 2 << " - " << k / 2 << " - " << 1 << '\n';
		return;
	}
	if (k % 4 == 1) {
		if (k == 1) {
			std::cout << "1 + 1 - 1\n";
			return;
		}
		if (k == 5) {
			std::cout << "5 - 4 - 2\n";
			return;
		}

		int delta = (k - 1) / 4;
		std::cout << delta + 1 << " - " << delta - 1 << " + " << 1 << '\n';
		return;
	}
	else {
		if (k == 3) {
			std::cout << "1 + 1 + 1\n";
			return;
		}

		int delta = (k + 1) / 4;
		std::cout << delta + 1 << " - " << delta - 1 << " - " << 1 << '\n';
	}
}

int main() {
	int t;
	Fast::cin >> t;

	for (int i = 0; i < t; i++) solve();
}
