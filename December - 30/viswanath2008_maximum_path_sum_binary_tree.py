import sys


def maximum_path_sum(tokens):
    values = [tokens[0]]
    left = [-1]
    right = [-1]
    token_index = 1
    parent = 0

    while parent < len(values) and token_index < len(tokens):
        if token_index < len(tokens):
            value = tokens[token_index]
            token_index += 1
            if value != -1:
                left[parent] = len(values)
                values.append(value)
                left.append(-1)
                right.append(-1)

        if token_index < len(tokens):
            value = tokens[token_index]
            token_index += 1
            if value != -1:
                right[parent] = len(values)
                values.append(value)
                left.append(-1)
                right.append(-1)

        parent += 1

    best = values[0]
    stack = [(0, False)]

    while stack:
        node, visited = stack.pop()
        if not visited:
            stack.append((node, True))
            if right[node] != -1:
                stack.append((right[node], False))
            if left[node] != -1:
                stack.append((left[node], False))
            continue

        left_gain = max(0, values[left[node]]) if left[node] != -1 else 0
        right_gain = max(0, values[right[node]]) if right[node] != -1 else 0
        node_value = values[node]
        best = max(best, node_value + left_gain + right_gain)
        values[node] = node_value + max(left_gain, right_gain)

    return best


def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return

    n = data[0]
    tokens = data[1 : n + 1]
    print(maximum_path_sum(tokens))


if __name__ == "__main__":
    main()
