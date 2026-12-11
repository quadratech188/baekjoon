#include "FastIO2.h"
#include "Vec2.h"
#include <algorithm>
#include <iostream>
#include <limits>

int main() {
	int N, M;
	Fast::cin >> N >> M;
	auto positions = Fast::cin.to_vec<Int2>(M);

	std::vector<int64_t> distances(M, std::numeric_limits<int64_t>::max());

	auto add_seat = [&](size_t index) {
		for (size_t i = 0; i < M; i++) {
			distances[i] = std::min(
				distances[i],
				(positions[i] - positions[index]).size2()
			);
		}
	};

	size_t first;
	Fast::cin >> first;
	add_seat(first - 1);
	std::cout << first << '\n';

	for (int i = 0; i < N - 1; i++) {
		auto it = std::ranges::max_element(distances);
		size_t index = it - distances.begin();

		add_seat(index);
		std::cout << index + 1 << '\n';
	}
}
