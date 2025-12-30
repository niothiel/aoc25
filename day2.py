def is_repeated_number(n):
    """Check if a number has its first half of digits equal to the second half."""
    s = str(n)
    if len(s) % 2 != 0:
        return False
    mid = len(s) // 2
    return s[:mid] == s[mid:]


def day2(practice=False):
    filename = f"input/2_{'practice' if practice else 'real'}.txt"
    with open(filename) as f:
        ranges = f.readline().strip()

    sum_repeated = 0
    for range_str in ranges.split(","):
        print(f"Handling range: {range_str}")
        from_val, to_val = map(int, range_str.split("-"))

        for i in range(from_val, to_val + 1):
            if is_repeated_number(i):
                print(f"Found repeated number: {i} in range: {range_str}")
                sum_repeated += i

    print(f"Total repeated sum: {sum_repeated}")


if __name__ == "__main__":
    day2()
