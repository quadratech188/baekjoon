import sys

cases = [(2026, 2027)]

for i, line in enumerate(reversed(sys.stdin.readlines())):
    parts = line.split(' if ')

    next_cases = []

    for case in cases:
        mod = parts[0].split(' ')

        prev = None

        if mod[3] == '-':
            X = int(mod[2])
            # [a, b - 1]
            # -> [X - b + 1, X - a]
            prev = (X - case[1] + 1, X - case[0] + 1)
        else:
            X = int(mod[4])
            prev = (case[0] - X, case[1] - X)

        if len(parts) == 1:
            next_cases.append(prev)
            continue

        condition = parts[1].split(' ')

        threshold = int(condition[2])

        if condition[1] == '<':
            if prev[0] < threshold:
                next_cases.append((prev[0], min(prev[1], threshold)))

            if threshold < case[1]:
                next_cases.append((max(case[0], threshold), case[1]))

        else:
            if threshold + 1 < prev[1]:
                next_cases.append((max(prev[0], threshold + 1), prev[1]))

            if case[0] < threshold + 1:
                next_cases.append((case[0], min(case[1], threshold + 1)))

    next_cases.sort()

    squashed = [next_cases[0]]

    for bound in next_cases:
        if squashed[-1][1] >= bound[0]:
            squashed[-1] = (squashed[-1][0], max(squashed[-1][1], bound[1]))
        else:
            squashed.append(bound)

    cases = squashed

print(sum(b - a for a, b in cases))
