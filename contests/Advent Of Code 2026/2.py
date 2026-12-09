
order = 'roygbv'

indices = {k: v for v, k in enumerate(order)}

position = 0

for next_color in input():
    position += 1
    while (position - indices[next_color]) % len(order) != 0:
        position += 1

print(position)
