#include "FastIO2.h"
#include <algorithm>
#include <iostream>
#include <variant>
#include "ModInt.h"
#include "Matrix.h"

int main() {
	int K, N;
	Fast::cin >> K >> N;

	Matrix<sm32_1e9_7> next(26, 26, 0);

	for (int i = 0; i < K; i++) {
		char a, b;
		Fast::cin >> a >> b;

		next(a - 'a', b - 'a') = 1;
	}

	Matrix<sm32_1e9_7> start(1, 26, 1);

	sm32_1e9_7 sum = 0;

	for (int l = 2; l <= N; l++) {
		start = start * next;

		for (auto index: start.keys()) {
			sum += start[index];
		}
	}

	std::cout << sum << '\n';
}
