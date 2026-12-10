#include "FastIO2.h"
#include "Matrix.h"
#include "GridGraph.h"
#include <cassert>
#include <iostream>
#include <map>
#include <queue>
#include <ranges>
#include <set>
#include <vector>

int solve() {
	int rows, columns;
	Fast::cin >> rows >> columns;

	Matrix<char> map(rows, columns);
	Fast::cin >> map;

	std::vector<Int2> robots;
	for (auto index: map.keys()) {
		if (map[index] == '@') {
			robots.push_back(index);
		}
	}

	std::vector<Int2> shelters;
	for (auto index: map.keys()) {
		if (map[index] == 'S') {
			shelters.push_back(index);
		}
	}

	GridGraph<decltype(map)> graph(map);
	Matrix<int> distances(rows, columns, -1);
	std::queue<Int2> queue;

	for (auto shelter: shelters) {
		distances[shelter] = 0;
		queue.push(shelter);
	}

	while (!queue.empty()) {
		auto current = queue.front();
		queue.pop();

		for (auto child: graph.children(current)) {
			if (child.value() == '#') continue;
			if (distances[child] != -1) continue;

			distances[child] = distances[current] + 1;
			queue.push(child);
		}
	}
	
	std::map<std::vector<Int2>, int> search_distances;

	// heuristic = (robots.size() + 1) * search_distance + sum(distance from each robot to shelter)
	// always increases with each step

	// - heuristic, robots, distance
	std::priority_queue<std::tuple<int, std::vector<Int2>, int>> pqueue;

	search_distances[robots] = 0;

	int heuristic = 0;
	for (auto robot: robots) {
		heuristic += distances[robot];
	}
	pqueue.emplace(- heuristic, robots, 0);

	while (!pqueue.empty()) {
		auto [heuristic, current, distance] = pqueue.top();
		pqueue.pop();

		heuristic = - heuristic;

		bool solution = true;
		for (auto robot: current) {
			if (map[robot] != 'S') solution = false;
		}
		if (solution) return distance;

		static std::array<Int2, 4> directions = {
			Int2( 1,  0),
			Int2(-1,  0),
			Int2( 0,  1),
			Int2( 0, -1),
		};

		if (distance > search_distances[current]) continue;

		for (auto direction: directions) {
			auto child = current;
			for (auto& robot: child) {
				if (map[robot + direction] != '#') {
					robot += direction;
				}
			}
			if (
				search_distances.contains(child)
				&& search_distances[child] <= distance + 1
			) continue;

			search_distances[child] = distance + 1;

			int child_heuristic = (robots.size() + 1) * (distance + 1);
			for (auto robot: child) {
				child_heuristic += distances[robot];
			}

			pqueue.emplace(-child_heuristic, child, distance + 1);
		}
	}

	assert(false && "no solution");
}

int main() {
	int t;
	Fast::cin >> t;

	int64_t answer = 1;

	for (int i = 0; i < t; i++) {
		std::cout << "Region " << i << '\n';
		int x = solve();
		std::cout << x << '\n';
		answer *= x;
	}

	std::cout << answer;
}
