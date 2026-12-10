import dataclasses
import heapq

_input = """
####
#@S#
####
"""

matrix = [list(s) for s in _input.strip().split()]
rows = len(matrix)
cols = len(matrix[0])
robots: list[tuple[int, int]] = []
shelters: list[tuple[int, int]] = []

transforms = ((-1, 0), (1, 0), (0, -1), (0, 1))


def neighbours(i, j) -> tuple[tuple[int, int], ...]:
    return tuple((i + t[0], j + t[1]) for t in transforms)


valid_moves = {}

for i in range(rows):
    for j in range(cols):
        if matrix[i][j] != "#":
            valid_moves[(i, j)] = tuple(
                (ni, nj) if matrix[ni][nj] != "#" else (i, j)
                for ni, nj in neighbours(i, j)
            )


def dfs(i: int, j: int) -> tuple[int, int]:
    stack = [(i, j)]
    visited = set()

    while stack:
        cur = stack.pop()

        if cur in visited:
            continue

        for n in neighbours(*cur):
            if matrix[n[0]][n[1]] != "#" and n not in visited:
                if matrix[n[0]][n[1]] == "S":
                    return n
                stack.append(n)

        visited.add(cur)


def pair_robots():
    """Finds the robots and pairs them with a shelter."""
    for i in range(rows):
        for j in range(cols):
            if matrix[i][j] == "@":
                robots.append((i, j))
                shelters.append(dfs(i, j))


pair_robots()


@dataclasses.dataclass
class State:
    robots: tuple[tuple[int, int]]
    cost: int

    def h(self) -> float:
        return max(
            abs(s[0] - r[0]) + abs(s[1] - r[1]) for r, s in zip(self.robots, shelters)
        )

    def g(self):
        return self.cost + self.h()

    def __lt__(self, other):
        return self.g() < other.g()

    def is_final(self):
        return all(r == s for r, s in zip(self.robots, shelters))

    def next(self):
        next_states = []

        for direction in range(4):
            new_robots = tuple(valid_moves[r][direction] for r in self.robots)

            if new_robots != self.robots:
                next_states.append(State(new_robots, self.cost + 1))

        return next_states


def main():
    q = []
    initial_state = State(robots=tuple(robots), cost=0)
    heapq.heappush(q, initial_state)
    visited = set()

    min_h = float("inf")

    while q:
        cur_state = heapq.heappop(q)

        if cur_state.robots in visited:
            continue

        visited.add(cur_state.robots)

        if cur_state.is_final():
            print("solution " + str(cur_state.cost))
            return

        h = cur_state.h()
        if h < min_h:
            min_h = h
            print(h)

        for new_state in cur_state.next():
            if new_state.robots not in visited:
                heapq.heappush(q, new_state)


if __name__ == "__main__":
    main()
