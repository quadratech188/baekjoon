import math
from collections import defaultdict
import sys

adj_list: defaultdict[int, set[int]] = defaultdict(lambda: set())

for line in sys.stdin.readlines():
    first, others = line.split('-')
    first = int(first)

    for other in others.split(','):
        other = int(other)
        adj_list[first].add(other)
        adj_list[other].add(first)

available_items = set(adj_list.keys())

side_length = int(math.sqrt(len(available_items)))

corner = next(k for k, v in adj_list.items() if len(v) == 2)
grid = []

row = [corner]
for _ in range(1, side_length):
    next_elem = (next(i for i in adj_list[row[-1]] & available_items if len(adj_list[i]) < 4))
    available_items.remove(next_elem)
    row.append(next_elem)

grid.append(row)

for _ in range(1, side_length):
    row = []

    next_elem = (adj_list[grid[-1][0]] & available_items).pop()
    available_items.remove(next_elem)
    row.append(next_elem)

    for i in range(1, side_length):
        next_elem = (adj_list[row[-1]] & adj_list[grid[-1][i]] & available_items).pop()
        available_items.remove(next_elem)
        row.append(next_elem)

    grid.append(row)

coordinates = {grid[i][j]: (i, j) for i in range(side_length) for j in range(side_length)}

print(coordinates[1], coordinates[2], coordinates[3], coordinates[4])
