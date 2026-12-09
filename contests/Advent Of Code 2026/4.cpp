#include "FastIO.h"
#include <algorithm>
#include <cassert>
#include <string>
#include <vector>

int solve(std::string& str) {
	std::vector<char> requirements;
	requirements.resize(str.size());
	for (size_t len = 1; len <= str.size(); len++) {
		std::ranges::fill(requirements, '\0');

		bool valid = true;

		for (size_t i = 0; i < str.size(); i++) {
			if (str[i] == '?') continue;

			char& stored = requirements[i % len];

			if (stored != '\0' && stored != str[i]) {
				valid = false;
				break;
			}

			stored = str[i];
		}

		if (valid) {
			return len;
		}
	}

	assert(false);
}

int main() {
	int cnt = 0;
	std::string line;

	while (std::getline(std::cin, line)) {
		cnt += solve(line);
	}

	std::cout << cnt;
}
