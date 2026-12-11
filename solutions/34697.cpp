#include "FastIO2.h"
#include "ListGraph2.h"
#include <algorithm>
#include <iostream>
#include <queue>
#include <variant>

int main() {
	int N, M;
	Fast::cin >> N >> M;

	auto heights = Fast::cin.to_vec<int>(N);

	ListGraph<std::monostate, std::monostate> graph(N);

	for (auto [a, b]: Fast::cin.to_range<std::pair<uint, uint>>(M)) {
		a--; b--;
		if (heights[a] < heights[b]) {
			graph.connect(a, b);
		}
		if (heights[b] < heights[a]) {
			graph.connect(b, a);
		}
	}

	std::queue<uint> queue;
	std::vector<bool> visited(N);

	int K;
	Fast::cin >> K;

	for (auto a: Fast::cin.to_range<uint>(K)) {
		a--;
		queue.push(a);
		visited[a] = true;
	}

	while (!queue.empty()) {
		auto current = queue.front();
		queue.pop();

		for (auto child: graph.children(current)) {
			if (visited[child]) continue;

			visited[child] = true;
			queue.push(child);
		}
	}

	std::cout << (std::ranges::all_of(visited, std::identity{})? "no flood\n": "flood\n");
}
