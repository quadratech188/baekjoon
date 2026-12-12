#include "Vec2.h"
#include <algorithm>
#include <ranges>

template <typename Points>
class ConvexHull {
public:
	ConvexHull(Points const& p): points(p) {}
	Points const& points;

	Int2 dir_from_origin(size_t i) const {
		return points[i] - points[0];
	}

	Int2 edge_dir(size_t i) const {
		return points[(i + 1) % points.size()] - points[i];
	}

	size_t edge_facing_dir(Int2 direction) const {
		auto det1 = dir_from_origin(1).cross(direction);
		if (det1 < 0) return 0;
		if (edge_dir(points.size() - 1).cross(direction) < 0) return points.size() - 1;
		if (det1 == 0) return 1;

		auto it = std::ranges::partition_point(
			std::ranges::iota_view(size_t(1), points.size()),
			[&](size_t i) {
				return dir_from_origin(i).cross(direction) > 0;
			}
		);
		return *it - 1;
	}

	bool contains_or_border(Int2 point) {
		size_t i = edge_facing_dir(point - points[0]);

		return edge_dir(i).cross(point - points[i]) >= 0;
	}
};
