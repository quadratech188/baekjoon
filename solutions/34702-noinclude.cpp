
#include <cmath>

template<typename T, typename T2 = T>
struct Vec2 {
	using type = T;
	
	T x, y;

	constexpr Vec2(T x, T y) noexcept: x(x), y(y) {}
	constexpr Vec2() noexcept : x(T()), y(T()) {}

	constexpr Vec2 operator+(const Vec2& other) const noexcept {
		return Vec2(this->x + other.x, this->y + other.y);
	}

	constexpr Vec2& operator+=(Vec2 const& other) noexcept {
		x += other.x;
		y += other.y;
		return *this;
	}

	constexpr Vec2 operator-(const Vec2& other) const noexcept {
		return Vec2(this->x - other.x, this->y - other.y);
	}

	constexpr Vec2& operator-=(Vec2 const& other) noexcept {
		x -= other.x;
		y -= other.y;
		return *this;
	}

	template<typename D>
	constexpr Vec2<D> operator/(const D other) const noexcept {
		return Vec2<D>(this->x / other, this->y / other);
	}

	constexpr Vec2 operator*(T const& other) const noexcept {
		return {x * other, y * other};
	}

	constexpr friend Vec2 operator*(T const& l, Vec2<T> const& r) noexcept {
		return {l * r.x, l * r.y};
	}

	constexpr bool operator<(const Vec2& other) const noexcept {
		if (this->x != other.x) return this->x < other.x;
		return this->y < other.y;
	}

	constexpr bool operator==(const Vec2& other) const noexcept {
		return this->x == other.x && this->y == other.y;
	}

	constexpr bool operator!=(const Vec2& other) const noexcept {
		return this->x != other.x || this->y != other.y;
	}

	constexpr Vec2 rotate(const double angle) const noexcept {
		return Vec2(
				x * std::cos(angle) - y * std::sin(angle),
				x * std::sin(angle) + y * std::cos(angle)
				);
	}

	constexpr T2 dot(const Vec2& other) const noexcept {
		return static_cast<T2>(this->x) * other.x
			+ static_cast<T2>(this->y) * other.y;
	}

	constexpr T2 cross(const Vec2& other) const noexcept {
		return static_cast<T2>(this->x) * other.y
			- static_cast<T2>(this->y) * other.x;
	}

	constexpr T2 size2() const noexcept {
		return static_cast<T2>(this->x) * this->x
			+ static_cast<T2>(this->y) * this->y;
	}

	constexpr auto length() const noexcept {
		return std::sqrt(size2());
	}

	constexpr auto theta() const noexcept {
		return std::atan2(y, x);
	}

	constexpr T taxi_distance(const Vec2& other) const noexcept {
		return std::abs(x - other.x) + std::abs(y - other.y);
	}

	constexpr static Vec2 zero() noexcept {
		return Vec2(0, 0);
	}

	constexpr static Vec2 one() noexcept {
		return Vec2(1, 1);
	}

	constexpr static Vec2 i() noexcept {
		return Vec2(1, 0);
	}

	constexpr static Vec2 j() noexcept {
		return Vec2(0, 1);
	}
};

template <typename IS, typename T, typename T2>
IS& operator>>(IS& is, Vec2<T, T2>& vec2) {
	is >> vec2.x >> vec2.y;
	return is;
}

template <typename OS, typename T, typename T2>
OS& operator<<(OS& os, Vec2<T, T2>& vec2) {
	os << vec2.x << ' ' << vec2.y;
	return os;
}

typedef Vec2<int32_t, int64_t> Int2;
typedef Vec2<double, double> Double2;
#include <ranges>
#include <unistd.h>
#include <vector>

#ifndef FASTISTREAM_BUFFER_SIZE
#define FASTISTREAM_BUFFER_SIZE 1 << 20
#endif

#ifndef FASTOSTREAM_BUFFER_SIZE
#define FASTOSTREAM_BUFFER_SIZE 1 << 20
#endif

namespace Fast {
	class istream {
	private:
		char buffer[FASTISTREAM_BUFFER_SIZE];
		char* ptr = buffer;
		char* end = buffer;

		inline char getchar() {
			if (ptr == end) {
				ssize_t size = read(STDIN_FILENO, buffer, sizeof(buffer));
				if (size <= 0) return EOF;
				ptr = buffer;
				end = buffer + size;
			}
			return *(ptr++);
		}
	public:
		template <typename T>
		inline istream& operator>>(T& val)
		requires std::is_integral_v<T> {
			char ch;
			val = 0;

			do {
				ch = getchar();
			} while (std::isspace(ch));

			// Optimized away for non-signed types
			bool negative = false;
			if constexpr (std::is_signed_v<T>) {
				if (ch == '-') {
					negative = true;
					ch = getchar();
				}
			}

			do {
				val = 10 * val + ch - '0';
				ch = getchar();
			} while ('0' <= ch && ch <= '9');

			if constexpr (std::is_signed_v<T>)
				if (negative) val = -val;

			return *this;
		}

		inline istream& operator>>(char& val) {
			do {
				val = getchar();
			} while (std::isspace(val));
			return *this;
		}

		template <typename T1, typename T2>
		inline istream& operator>>(std::pair<T1, T2>& pair) {
			(*this) >> pair.first >> pair.second;
			return *this;
		}

		template <typename... Ts>
		inline istream& operator>>(std::tuple<Ts...>& tuple){
			std::apply([this](auto&... x) {(((*this) >> x), ...);}, tuple);
			return *this;
		}

		template <typename T>
		std::vector<T> to_vec(uint size) {
			std::vector<T> result(size);

			for (auto& val: result)
				(*this) >> val;

			return result;
		}

		template <typename T>
		auto to_range(uint size) {
			return std::views::iota(0u, size)
				| std::views::transform([this](uint) {
				T temp;
				(*this) >> temp;
				return temp;
				});
		}
	};

	istream cin;
}
#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>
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
