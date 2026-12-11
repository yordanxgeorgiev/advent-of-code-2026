import dataclasses

_input = """
"""


@dataclasses.dataclass
class Range:
    start: int
    end: int
    value: int


def print_ranges(ranges: list[Range]):
    for r in ranges:
        print(f"({r.start}, {r.end}, {r.value})", end=", ")
    print()


def split_range(ranges: list[Range], n: int) -> list[Range]:
    result = []

    for r in ranges:
        if r.start < n <= r.end:
            result.append(Range(r.start, n - 1, r.value))
            result.append(Range(n, r.end, r.value))
        else:
            result.append(r)

    return result


def main():
    ranges = [Range(2026, 2026, 2026)]

    lines = [line for line in reversed(_input.splitlines()) if line.strip()]

    for line in lines:
        tokens = line.split()

        if tokens[2] == "acc":
            n = int(tokens[4])
            sign = 1
        else:
            n = int(tokens[2])
            sign = -1

        if "if" not in tokens:
            if sign == 1:
                ranges = [Range(r.start - n, r.end - n, r.value) for r in ranges]
            else:
                ranges = [Range(n - r.end, n - r.start, r.value) for r in ranges]
            continue

        a = int(tokens[8])
        result = []

        for r in ranges:
            if sign == 1:
                updated = Range(r.start - n, r.end - n, r.value)
            else:
                updated = Range(n - r.end, n - r.start, r.value)

            if tokens[7] == "<":
                if updated.start < a:
                    result.append(
                        Range(updated.start, min(updated.end, a - 1), r.value)
                    )
                if r.end >= a:
                    result.append(Range(max(r.start, a), r.end, r.value))
            else:
                if updated.end > a:
                    result.append(
                        Range(max(updated.start, a + 1), updated.end, r.value)
                    )
                if r.start <= a:
                    result.append(Range(r.start, min(r.end, a), r.value))

        result.sort(key=lambda r: r.start)

        ranges = []

        for r in result:
            if not ranges or r.start > ranges[-1].end + 1:
                ranges.append(r)
            else:
                ranges[-1].end = max(ranges[-1].end, r.end)

        # print(line)
        # print_ranges(ranges)

    count = sum(r.end - r.start + 1 for r in ranges)
    print(count)


if __name__ == "__main__":
    main()
