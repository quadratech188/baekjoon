#include "FastIO2.h"
#include <iostream>
#include <algorithm>

int main() {
	int N;
	Fast::cin >> N;

	auto heights = Fast::cin.to_vec<int>(N);

	size_t max_index = std::ranges::max_element(heights) - heights.begin();

	int64_t cost = 0;

	for (size_t i = 0; i < max_index; i++) {
		if (heights[i] < heights[i + 1]) {
			cost += heights[i + 1] - heights[i];
		}
	}

	for (size_t i = max_index; i < N - 1; i++) {
		if (heights[i] > heights[i + 1]) {
			cost += heights[i] - heights[i + 1];
		}
	}

	std::cout << cost << '\n';
}
