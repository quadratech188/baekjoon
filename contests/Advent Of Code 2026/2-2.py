order = 'roygbv'

indices = {k: v for v, k in enumerate(order)}

priority = 'rvbgyo'

priority_indices = {k: v for v, k in enumerate(priority)}

sorted_instructions = sorted(list(input()), key=lambda a: priority_indices[a])
print(''.join(sorted_instructions))
