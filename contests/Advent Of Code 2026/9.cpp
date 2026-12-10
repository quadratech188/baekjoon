#include "Matrix.h"
#include <algorithm>
#include <array>
#include <cassert>
#include <iostream>

enum Edge {
	Top = 1,
	Bottom = 2,
	Left = 4,
	Right = 8
};

int edges_of_char(char c) {
	switch(c) {
	case '#':
		return 0;
	case '|':
		return Top | Bottom;
	case '-':
		return Left | Right;
	case 'F':
		return Bottom | Right;
	case '7':
		return Bottom | Left;
	case 'L':
		return Top | Right;
	case 'J':
		return Top | Left;
	}
	assert(false && "invalid char");
}

char char_from_edges(int edges) {
	switch(edges) {
	case 0:
		return '#';
	case Top | Bottom:
		return '|';
	case Left | Right:
		return '-';
	case Bottom | Right:
		return 'F';
	case Bottom | Left:
		return '7';
	case Top | Right:
		return 'L';
	case Top | Left:
		return 'J';
	}

	assert(false && "edge set invalid");
}

enum EdgeState {
	Unknown = 0,
	Yes = 1,
	No = 2
};

Matrix<char> map(0, 0);

EdgeState get_state(Int2 pos, Edge dir) {
	if (dir == Top) {
		if (!map.bounds_check(pos.x - 1, pos.y)) return No;
		char val = map(pos.x - 1, pos.y);
		if (val == '.') return Unknown;
		return (edges_of_char(val) & Bottom)? Yes: No;
	}
	else if (dir == Bottom) {
		if (!map.bounds_check(pos.x + 1, pos.y)) return No;
		char val = map(pos.x + 1, pos.y);
		if (val == '.') return Unknown;
		return (edges_of_char(val) & Top)? Yes: No;
	}
	else if (dir == Left) {
		if (!map.bounds_check(pos.x, pos.y - 1)) return No;
		char val = map(pos.x, pos.y - 1);
		if (val == '.') return Unknown;
		return (edges_of_char(val) & Right)? Yes: No;
	}
	else {
		if (!map.bounds_check(pos.x, pos.y + 1)) return No;
		char val = map(pos.x, pos.y + 1);
		if (val == '.') return Unknown;
		return (edges_of_char(val) & Left)? Yes: No;
	}
}

int base_time(char c) {
	switch(c) {
	case '|':
		return 2;
	case '-':
		return 3;
	case 'F':
		return 5;
	case '7':
		return 7;
	case 'L':
		return 11;
	case 'J':
		return 13;
	}
}

int64_t print_time() {
	int64_t result = 0;
	for (auto index: map.keys()) {
		char c = map[index];

		if (c == '#' || c == '.') continue;

		result += (1 + index.x + 1000 * index.y) * base_time(c);
	}
	return result;
}

int main() {
	size_t r, c;
	std::cin >> r >> c;

	map = Matrix<char>(r, c);

	std::cin >> map;

	bool changed = true;
	while (changed) {
		changed = false;
		for (auto index: map.keys()) {
			if (map[index] != '.') continue;
			std::array<std::pair<EdgeState, Edge>, 4> candidates;

			candidates[0] = {get_state(index, Top), Top};
			candidates[1] = {get_state(index, Bottom), Bottom};
			candidates[2] = {get_state(index, Left), Left};
			candidates[3] = {get_state(index, Right), Right};

			std::ranges::sort(candidates);

			bool found = false;
			int edges = 0;

			if (candidates[1].first != Unknown) { // 3 Knowns
				found = true;
				int yes_count = 0;

				for (auto [s, e]: candidates) {
					if (s == Yes) {
						yes_count ++;
						edges |= e;
					}
				}
				if (yes_count == 1) {
					edges |= candidates[0].second;
				}
			}
			else if (candidates[2].first != Unknown) { // 2 Knowns
				if (candidates[2].first == candidates[3].first) {
					found = true;
					if (candidates[2].first == Yes) {
						edges = candidates[2].second
							| candidates[3].second;
					}
					else {
						edges = candidates[0].second
							| candidates[1].second;
					}
				}
			}

			if (found) {
				map[index] = char_from_edges(edges);
				changed = true;
			}
		}
	}
	std::cout << map;

	std::cout << print_time();
}
