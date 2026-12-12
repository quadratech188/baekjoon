#include "Vec2.h"
#include "FastIO2.h"
#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>
#include "ConvexHull.h"

template <typename P>
size_t detaching_vertex(ConvexHull<P> const& hull, Int2 point, size_t facing_edge, size_t opposite_edge) {
	size_t size = (facing_edge + hull.points.size() - opposite_edge) % hull.points.size();

	size_t i = *std::ranges::partition_point(
		std::ranges::iota_view(size_t(1), size + 1),
		[&](size_t i) {
			size_t index = (opposite_edge + i) % hull.points.size();
			return hull.edge_dir(index).cross(point - hull.points[index]) > 0;
		}
	);

	return (opposite_edge + i) % hull.points.size();
}

template <typename P>
size_t attaching_vertex(ConvexHull<P> const& hull, Int2 point, size_t facing_edge, size_t opposite_edge) {
	size_t size = (opposite_edge + hull.points.size() - facing_edge) % hull.points.size();

	size_t i = *std::ranges::partition_point(
		std::ranges::iota_view(size_t(1), size + 1),
		[&](size_t i) {
			size_t index = (facing_edge + i) % hull.points.size();
			return hull.edge_dir(index).cross(point - hull.points[index]) <= 0;
		}
	);

	return (facing_edge + i) % hull.points.size();
}

template <typename Hull>
class PatchedHull;

template <typename Points>
class PatchedHull {
public:
	PatchedHull(Points const& points, Int2 point): hull(points), extra_point(point) {
		size_t facing_edge = hull.edge_facing_dir(extra_point - hull.points[0]);

		if (hull.edge_dir(facing_edge).cross(extra_point - hull.points[facing_edge]) >= 0) {
			just_pass_through = true;
			return;
		}
		just_pass_through = false;

		size_t opposite_edge = hull.edge_facing_dir(hull.points[0] - extra_point);

		begin_vertex = attaching_vertex(hull, point, facing_edge, opposite_edge);
		end_vertex = detaching_vertex(hull, point, facing_edge, opposite_edge);
	}
private:
	ConvexHull<Points> hull;
	Int2 extra_point;
	bool just_pass_through;
	size_t begin_vertex;
	size_t end_vertex;
public:
	// Indexing:
	// 0 -> point
	// [1 .. ?] -> begin_vertex .. end_vertex
	
	size_t size() const {
		if (just_pass_through) {
			return hull.points.size();
		}

		if (begin_vertex < end_vertex) {
			return 2 + end_vertex - begin_vertex;
		}
		else {
			return 2 + (end_vertex + hull.points.size()) - begin_vertex;
		}
	}

	Int2 operator[](size_t index) const {
		if (just_pass_through) {
			return hull.points[index];
		}

		if (index == 0) return extra_point;
		index --;
		return hull.points[(begin_vertex + index) % hull.points.size()];
	}
};

int main() {

	int N;
	Fast::cin >> N;

	int M, K;
	Fast::cin >> M >> K;

	auto points = Fast::cin.to_vec<Int2>(N);

	auto qs = Fast::cin.to_vec<Int2>(M);
	for (auto [i, j]: Fast::cin.to_range<std::pair<size_t, size_t>>(K)) {
		PatchedHull p1(points, qs[i - 1]);
		PatchedHull p2(p1, qs[j - 1]);

		std::cout << p2.size() << '\n';
	}
}
