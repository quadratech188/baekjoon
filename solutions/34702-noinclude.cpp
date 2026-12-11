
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
#include <initializer_list>
#include <iostream>
#include <limits>
#include <numeric>
#include <vector>

enum Contain {
	Inside,
	Border,
	Outside
};

bool sort_by_atan2(Int2 a, Int2 b) {
	auto less_than_pi = [](Int2 x) {
		if (x == Int2::zero()) {
			assert(false && "0 passed to atan2");
		}
		
		if (x.x >= 0) {
			return x.y >= 0;
		}
		else {
			return x.y > 0;
		}
	};

	if (less_than_pi(a) != less_than_pi(b)) {
		return less_than_pi(a) > less_than_pi(b);
	}

	return a.cross(b) > 0;
}

template <typename S>
Int2 edge_dir(S const& shell, size_t index) {
	return shell.point((index + 1) % shell.size())
		- shell.point(index);
}

template <typename S>
size_t one_facing_edge(S const& shell, Int2 point) {
	Int2 direction = point - shell.point(0);

	size_t i;

	if (edge_dir(shell, 0).cross(direction) < 0) {
		i = 0;
	}
	else if (edge_dir(shell, shell.size() - 1).cross(direction) < 0) {
		i = shell.size() - 1;
	}
	else if (edge_dir(shell, 0).cross(direction) == 0) {
		i = 1;
	}
	else {
		auto it = std::ranges::partition_point(
			std::ranges::iota_view(size_t(1), shell.size()),
			[&](size_t i) {
				return (shell.point(i) - shell.point(0)).cross(direction) > 0;
			}
		);
		i = *it - 1;
	}

	assert(edge_dir(shell, i).cross(point - shell.point(i)) < 0 && "facing_edge is wrong");

	return i;
}

template <typename S>
size_t one_opposite_edge(S const& shell, Int2 point) {
	Int2 direction = point - shell.point(0);

	size_t i;

	if (edge_dir(shell, 0).cross(direction) > 0) {
		i = 0;
	}
	else if (edge_dir(shell, shell.size() - 1).cross(direction) > 0) {
		i = shell.size() - 1;
	}
	else if (edge_dir(shell, 0).cross(direction) == 0) {
		i = 1;
	}
	else {
		auto it = std::ranges::partition_point(
			std::ranges::iota_view(size_t(1), shell.size()),
			[&](size_t i) {
				return (shell.point(i) - shell.point(0)).cross(direction) < 0;
			}
		);
		i = *it - 1;
	}

	assert(edge_dir(shell, i).cross(point - shell.point(i)) > 0 && "opposite_edge is wrong");

	return i;
}

template <typename S>
size_t detaching_vertex(S const& shell, Int2 point, size_t facing_edge, size_t opposite_edge) {
	size_t size = (facing_edge + shell.size() - opposite_edge) % shell.size();
	size_t i = *std::ranges::partition_point(
		std::ranges::iota_view(size_t(1), size + 1),
		[&](size_t i) {
			size_t index = (opposite_edge + i) % shell.size();
			return edge_dir(shell, index).cross(point - shell.point(index)) > 0;
		}
	);

	return (opposite_edge + i) % shell.size();
}

template <typename S>
size_t attaching_vertex(S const& shell, Int2 point, size_t facing_edge, size_t opposite_edge) {
	size_t size = (opposite_edge + shell.size() - facing_edge) % shell.size();

	size_t i = *std::ranges::partition_point(
		std::ranges::iota_view(size_t(1), size + 1),
		[&](size_t i) {
			size_t index = (facing_edge + i) % shell.size();
			return edge_dir(shell, index).cross(point - shell.point(index)) <= 0;
		}
	);

	return (facing_edge + i) % shell.size();
}

class Shell {
public:
	Shell(std::vector<Int2> const& points) {
		std::vector<size_t> indices(points.size());
		std::iota(indices.begin(), indices.end(), 0);
		std::ranges::sort(indices, [&](size_t a, size_t b) {
			auto edge_dir = [&](size_t x) {
				return points[(x + 1) % points.size()] - points[x];
			};

			return sort_by_atan2(edge_dir(a), edge_dir(b));
		});

		ordered_points.resize(points.size());

		for (size_t i = 0; i < indices.size(); i++) {
			ordered_points[i] = points[indices[i]];
		}

		bottom_range = {0, 0};
		top_range = {std::numeric_limits<size_t>::max(), std::numeric_limits<size_t>::min()};
		for (size_t i = 1; i < indices.size(); i++) {
			if (ordered_points[i].y == ordered_points[0].y) {
				bottom_range.second = i;
			}

			auto [x1, y1] = edge_dir(*this, i - 1);
			auto [x2, y2] = edge_dir(*this, i);

			if (y1 > 0 && y2 <= 0) {
				top_range.first = i;
			}
			if (y1 >= 0 && y2 < 0) {
				top_range.second = i;
			}
		}
	}
private:
	std::vector<Int2> ordered_points;
	std::pair<size_t, size_t> bottom_range;
	std::pair<size_t, size_t> top_range;
public:
	auto begin() const {
		return ordered_points.begin();
	}
	auto end() const {
		return ordered_points.end();
	}
	Int2 point(size_t i) const {
		return ordered_points[i];
	}
	size_t size() const {
		return ordered_points.size();
	}

	Contain point_in_shell(Int2 point) const {
		if (point.y < ordered_points[bottom_range.first].y) return Outside;
		if (point.y > ordered_points[top_range.first].y) return Outside;

		auto rising_it = std::partition_point(
			ordered_points.begin() + bottom_range.second + 1,
			ordered_points.begin() + top_range.first + 1,
			[&](Int2 p) {
				return p.y < point.y;
			}
		);

		size_t rising_edge = rising_it - ordered_points.begin() - 1;

		auto falling_it = std::partition_point(
			ordered_points.begin() + top_range.second + 1,
			ordered_points.end(),
			[&](Int2 p) {
				return p.y > point.y;
			}
		);

		size_t falling_edge = falling_it - ordered_points.begin() - 1;

		int64_t det1 = edge_dir(*this, rising_edge).cross(point - ordered_points[rising_edge]);
		int64_t det2 = edge_dir(*this, falling_edge).cross(point - ordered_points[falling_edge]);

		if (det1 < 0 || det2 < 0) return Outside;
		if (det1 == 0 || det2 == 0) return Border;

		if (point.y == ordered_points[bottom_range.first].y) return Border;
		if (point.y == ordered_points[top_range.first].y) return Border;
		return Inside;
	}
};

template <typename S>
class PatchedShell {
public:
	PatchedShell(S const& shell, Int2 point): shell(shell), extra_point(point) {
		if (shell.point_in_shell(point) != Outside) {
			just_pass_through = true;
			return;
		}
		just_pass_through = false;

		size_t f = one_facing_edge(shell, point);
		size_t o = one_opposite_edge(shell, point);

		begin_vertex = attaching_vertex(shell, point, f, o);
		end_vertex = detaching_vertex(shell, point, f, o);
	}
private:
	S const& shell;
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
			return shell.size();
		}

		if (begin_vertex < end_vertex) {
			return 2 + end_vertex - begin_vertex;
		}
		else {
			return 2 + (end_vertex + shell.size()) - begin_vertex;
		}
	}

	Int2 point(size_t index) const {
		if (just_pass_through) {
			return shell.point(index);
		}

		if (index == 0) return extra_point;
		index --;
		return shell.point((begin_vertex + index) % shell.size());
	}

	Contain point_in_shell(Int2 point) const {
		Contain source = shell.point_in_shell(point);

		if (just_pass_through) {
			return source;
		}

		// triangle
		Int2 a = extra_point;
		Int2 b = shell.point(begin_vertex);
		Int2 c = shell.point(end_vertex);
		int64_t det1 = (b - a).cross(point - a);
		int64_t det2 = (c - b).cross(point - b);
		int64_t det3 = (a - c).cross(point - c);

		if (source == Inside) return Inside;
		if (det1 > 0 && det2 > 0 && det3 > 0) return Inside;

		if (source == Border) return Border;
		if (det1 >= 0 && det2 >= 0 && det3 >= 0) return Border;

		return Outside;
	}
};

int main() {

	int N;
	Fast::cin >> N;

	int M, K;
	Fast::cin >> M >> K;

	Shell shell(Fast::cin.to_vec<Int2>(N));

	/*
	int Q;
	Fast::cin >> Q;

	for (auto q: Fast::cin.to_range<Int2>(Q)) {
		Contain inside = shell.point_in_shell(q);
		std::cout << "inside: " << inside << '\n';
		if (inside == Outside) {
			size_t facing_edge = one_facing_edge(shell, q);
			size_t opposite_edge = one_opposite_edge(shell, q);
			std::cout << "facing_edge: " << facing_edge << '\n';
			std::cout << "opposite_edge: " << opposite_edge << '\n';

			size_t vertex1 = detaching_vertex(
				shell, q, facing_edge, opposite_edge
			);
			size_t vertex2 = attaching_vertex(
				shell, q, facing_edge, opposite_edge
			);
			std::cout << "vertex1: " << vertex1 << '\n';
			std::cout << "vertex2: " << vertex2 << '\n';
		}
	}
	*/

	auto qs = Fast::cin.to_vec<Int2>(M);
	for (auto [i, j]: Fast::cin.to_range<std::pair<size_t, size_t>>(K)) {
		PatchedShell<Shell> s1(shell, qs[i - 1]);
		PatchedShell<decltype(s1)> s2(s1, qs[j - 1]);

		std::cout << s2.size() << '\n';
	}
}
