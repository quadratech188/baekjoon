import math


'''
target_length = start + length

password = list(seed)
print(password)

N = 0

while True:
    password += list(reversed(password[N:2 * N + 1]))

    if len(password) >= target_length: break

    N += 1

print(''.join(password[start:start+length]))
'''

# seed len = len(seed) + N * (N + 1) / 2
# N*2 + N + 2 * len(seed) - 2 * seed len = 0

# Which step provides index i
def N(i: int) -> float:
    if i < len(seed):
        return 0
    i += 1
    return (-1 + math.sqrt(1 - 8 * len(seed) + 8 * i)) / 2

def length(N: int) -> int:
    return len(seed) + N * (N + 1) // 2

def password(start: int, end: int):
    print(start, end)
    a = N(start)
    b = N(end - 1)

    if math.ceil(a) != math.ceil(b):
        return password(start, length(math.ceil(a))) + password(length(math.ceil(a)), end)

    step = math.ceil(a)

    if step == 0:
        return seed[start:end]

    relevant_bounds = (length(step - 1), length(step) - 1)
    selected = (start, end - 1)

    source = (step - 1, 2 * step - 2)

    return password(
        relevant_bounds[1] - selected[1] + source[0],
        relevant_bounds[1] - selected[0] + source[0] + 1
    )[::-1]

seed = input().removeprefix('Seed: ')
seed_start = int(input().removeprefix('Password start: '))
seed_start -= 1
seed_start += 100000000000000
seed_length = int(input().removeprefix('Password length: '))

print(password(seed_start, seed_start + seed_length))
