#include "FastIO2.h"
#include <iostream>
#include "Matrix.h"
#include "Bounds2.h"

int main() {
	Matrix<char> map(141, 141);
	Fast::cin >> map;

	int cnt = 0;

	for (int bounding_size = 1; bounding_size < std::min(map.size().x, map.size().y); bounding_size++) {
		for (int offset = 0; offset < bounding_size; offset++) {
			auto corners = {
				Int2(offset, 0),
				Int2(bounding_size, offset),
				Int2(bounding_size - offset, bounding_size),
				Int2(0, bounding_size - offset)
			};

			for (auto index: Range2(map.size())
					.pad(Int2::zero(), Int2::one() * bounding_size)) {
				bool valid = true;
				for (auto corner: corners) {
					valid &= (map[index + corner] == '#');
				}

				if (valid) cnt++;
			}
		}
	}
	std::cout << cnt;
}
