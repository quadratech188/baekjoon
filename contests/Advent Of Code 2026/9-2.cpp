#include <algorithm>
#include <array>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>

// Every non-wall cell has degree two, and all selected edges form one cycle.
class Solver {
    struct Edge { int a, b, state = -1; };
    struct Change { int edge, child; };
    int rows, cols, cells = 0;
    std::vector<std::string> grid;
    std::vector<std::array<int, 4>> adjacent;
    std::vector<Edge> edges;
    std::vector<int> parent, size, selected, unknown;
    std::vector<Change> trail;
    std::vector<int> pending;

    int root(int v) const {
        while (parent[v] != v) v = parent[v];
        return v;
    }

    bool assign(int e, int value) {
        if (edges[e].state != -1) return edges[e].state == value;
        auto& edge = edges[e];
        int a = root(edge.a), b = root(edge.b), child = -1;
        if (value) {
            if (selected[edge.a] == 2 || selected[edge.b] == 2) return false;
            // A closed component cannot ever connect to the remaining cells.
            if (a == b && size[a] != cells) return false;
            if (a != b) {
                if (size[a] < size[b]) std::swap(a, b);
                child = b;
                parent[b] = a;
                size[a] += size[b];
            }
        }
        trail.push_back({e, child});
        edge.state = value;
        for (int v : {edge.a, edge.b}) {
            --unknown[v];
            selected[v] += value;
            pending.push_back(v);
        }
        return true;
    }

    bool propagate() {
        while (!pending.empty()) {
            int v = pending.back();
            pending.pop_back();
            if (selected[v] > 2 || selected[v] + unknown[v] < 2) return false;
            for (int e : adjacent[v]) {
                if (e < 0 || edges[e].state != -1) continue;
                int value = -1;
                if (selected[v] == 2) value = 0;
                else if (selected[v] + unknown[v] == 2) value = 1;
                else {
                    const auto& edge = edges[e];
                    int a = root(edge.a), b = root(edge.b);
                    if (a == b && size[a] < cells) value = 0;
                }
                if (value != -1 && !assign(e, value)) return false;
            }
        }
        return true;
    }

    void rollback(std::size_t mark) {
        pending.clear();
        while (trail.size() > mark) {
            auto [e, child] = trail.back();
            trail.pop_back();
            auto& edge = edges[e];
            for (int v : {edge.a, edge.b}) {
                ++unknown[v];
                selected[v] -= edge.state;
            }
            if (child != -1) {
                size[parent[child]] -= size[child];
                parent[child] = child;
            }
            edge.state = -1;
        }
    }

    bool search() {
        if (!propagate()) return false;
        // Unions can create a newly forbidden edge away from their endpoints.
        bool changed;
        do {
            changed = false;
            for (int e = 0; e < static_cast<int>(edges.size()); ++e) {
                const auto& edge = edges[e];
                if (edge.state != -1) continue;
                int a = root(edge.a), b = root(edge.b);
                if (a == b && size[a] < cells) {
                    if (!assign(e, 0)) return false;
                    changed = true;
                }
            }
            if (!propagate()) return false;
        } while (changed);

        int best = -1, best_options = 5, best_size = -1;
        for (int v = 0; v < rows * cols; ++v) {
            if (selected[v] == 2 || grid[v / cols][v % cols] == '#') continue;
            for (int e : adjacent[v]) {
                if (e < 0 || edges[e].state != -1) continue;
                const auto& edge = edges[e];
                int score = size[root(edge.a)] + size[root(edge.b)];
                if (unknown[v] < best_options ||
                    (unknown[v] == best_options && score > best_size)) {
                    best = e;
                    best_options = unknown[v];
                    best_size = score;
                }
            }
        }
        if (best == -1) return true;
        auto mark = trail.size();
        if (assign(best, 1) && search()) return true;
        rollback(mark);
        if (assign(best, 0) && search()) return true;
        rollback(mark);
        return false;
    }

    static int mask(char c) {
        switch (c) {
        case '|': return 3;
        case '-': return 12;
        case 'F': return 10;
        case '7': return 6;
        case 'L': return 9;
        case 'J': return 5;
        default: return 0;
        }
    }

public:
    bool run() {
        if (!(std::cin >> rows >> cols) || rows <= 0 || cols <= 0) return false;
        grid.resize(rows, std::string(cols, '#'));
        for (auto& row : grid)
            for (char& c : row)
                if (!(std::cin >> c)) return false;
        int n = rows * cols;
        adjacent.resize(n, {-1, -1, -1, -1});
        parent.resize(n);
        std::iota(parent.begin(), parent.end(), 0);
        size.assign(n, 1);
        selected.assign(n, 0);
        unknown.assign(n, 0);
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                if (grid[r][c] == '#') continue;
                ++cells;
                int v = r * cols + c;
                for (int d : {1, 3}) {
                    int nr = r + (d == 1), nc = c + (d == 3);
                    if (nr >= rows || nc >= cols || grid[nr][nc] == '#') continue;
                    int w = nr * cols + nc, e = static_cast<int>(edges.size());
                    edges.push_back({v, w});
                    adjacent[v][d] = adjacent[w][d ^ 1] = e;
                    ++unknown[v];
                    ++unknown[w];
                }
            }
        }
        for (int v = 0; v < n; ++v) {
            char c = grid[v / cols][v % cols];
            if (c == '#') continue;
            pending.push_back(v);
            if (c == '.') continue;
            int bits = mask(c);
            if (!bits) return false;
            for (int d = 0; d < 4; ++d) {
                int e = adjacent[v][d], value = (bits >> d) & 1;
                if (e < 0) { if (value) return false; }
                else if (!assign(e, value)) return false;
            }
        }
        if (!search()) return false;
        const char chars[16] = {'#', 0, 0, '|', 0, 'J', '7', 0,
                                0, 'L', 'F', 0, '-', 0, 0, 0};
        const int times[16] = {0, 0, 0, 2, 0, 13, 7, 0,
                               0, 11, 5, 0, 3, 0, 0, 0};
        std::int64_t total = 0;
        for (int v = 0; v < n; ++v) {
            int bits = 0;
            for (int d = 0; d < 4; ++d) {
                int e = adjacent[v][d];
                if (e >= 0 && edges[e].state == 1) bits |= 1 << d;
            }
            grid[v / cols][v % cols] = chars[bits];
            total += (1LL + v / cols + 1000LL * (v % cols)) * times[bits];
        }
        for (const auto& row : grid) {
            for (char c : row) std::cout << c << ' ';
            std::cout << '\n';
        }
        std::cout << total << '\n';
        return true;
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    Solver solver;
    if (!solver.run()) {
        std::cerr << "No solution\n";
        return 1;
    }
}
