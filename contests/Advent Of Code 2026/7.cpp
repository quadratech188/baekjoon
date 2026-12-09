#include "Vec2.h"
#include "Compress.h"
#include <iostream>
#include <sstream>
#include <string>
#include <variant>
#include <vector>

struct PositionInfo {
	enum {
		ABSOLUTE,
		RELATIVE,
		BETWEEN,
		EXTEND
	} type;

	Int2 pos;
	size_t b, c;
};

int main() {
	Compress<std::string> compress;
	std::string buf;

	std::vector<std::vector<PositionInfo>> info;

	while(std::cin >> buf) {
		size_t a = compress.add(buf);

		std::cin >> buf;
		std::cin >> buf;
		if (buf == "at") {
			Int2 pos;

			char comma;
			std::cin >> pos.x >> comma >> pos.y;

			info.resize(std::max(info.size(), a + 1));
			info[a].push_back(PositionInfo {
				.type = PositionInfo::ABSOLUTE,
				.pos = pos
			});
		}
		else if (buf == "between") {
			std::cin >> buf;
			size_t b = compress.add(buf);
			std::cin >> buf >> buf;
			size_t c = compress.add(buf);

			info.resize(std::max(info.size(), a + 1));
			info[a].push_back(PositionInfo {
				.type = PositionInfo::BETWEEN,
				.b = b,
				.c = c
			});
		}
		else {
			std::stringstream ss(buf);
			Int2 delta;

			char comma;
			ss >> delta.x >> comma >> delta.y;

			std::cin >> buf >> buf;
			size_t b = compress.add(buf);

			info.resize(std::max(info.size(), a + 1));
			info[a].push_back(PositionInfo {
				.type = PositionInfo::RELATIVE,
				.pos = delta,
				.b = b
			});
		}
	}

	bool changed = true;
	while (changed) {
		changed = false;


	}
}
