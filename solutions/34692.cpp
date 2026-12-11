#include "FastIO2.h"
#include <algorithm>
#include <iostream>

int main() {
	int N, M, K;
	Fast::cin >> N >> M >> K;

	std::vector<int> wait_times(M, 0);

	for (auto t: Fast::cin.to_range<int>(N)) {
		*std::ranges::min_element(wait_times) += t;
	}

	std::cout << (std::ranges::min(wait_times) > K? "GO": "WAIT");
}
