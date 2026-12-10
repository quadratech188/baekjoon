#include "FastIO2.h"
#include "Matrix.h"
#include "GridGraph.h"
#include <cassert>
#include <iostream>
#include <unordered_map>
#include <vector>

int solve() {
	int row, columns;
	Fast::cin >> row >> columns;

	Matrix<char> map(row, columns);
	Fast::cin >> map;

	std::vector<Int2> robots;
	for (auto index: map.keys()) {
		if (map[index] == '@') {
			robots.push_back(index);
		}
	}

	// i lost the code :(
	

}

int main() {
	int t;
	Fast::cin >> t;

	int64_t answer = 1;

	for (int i = 0; i < t; i++) {
		std::cout << "Region " << i << '\n';
		answer *= solve();
	}

	std::cout << answer;
}
