from collections import defaultdict, deque

GridType = list[list[str]]
DistanceType = list[list[int | None]]

N_GRIDS = 36
ROWS: int = 19
COLS: int = 19
MID = ROWS // 2
RECURSION_DEPTH = 10

ENTRANCES = ((0, MID), (MID, COLS - 1), (ROWS - 1, MID), (MID, 0))
TRANSFORMS = ((-1, 0), (0, 1), (1, 0), (0, -1))


def bfs(
    grid: GridType, entrance: int, exit: int, costs: dict[str, DistanceType]
) -> int | None:
    # queue items are (i, j, t, cost), t is where the tile was entered from (0-3, top-right-bot-left)
    queue: deque[tuple[int, int, int, int]] = deque()
    visited = {}
    best = None

    queue.append((*ENTRANCES[entrance], entrance, 0))

    while queue:
        cur_i, cur_j, cur_t, cur_dist = queue.popleft()

        prev_best = visited.get((cur_i, cur_j, cur_t))
        if prev_best and cur_dist >= prev_best:
            continue
        if (cur_i, cur_j) == ENTRANCES[exit]:
            c = cur_dist + (costs[grid[cur_i][cur_j]][cur_t][exit] or 0)
            best = min(best or c, c)

        visited[(cur_i, cur_j, cur_t)] = cur_dist

        for k, (t_i, t_j) in enumerate(TRANSFORMS):
            next_i = cur_i + t_i
            next_j = cur_j + t_j
            if not (
                next_i < 0
                or next_i >= ROWS
                or next_j < 0
                or next_j >= COLS
                or grid[next_i][next_j] == "#"
            ):
                if cost := costs[grid[cur_i][cur_j]][cur_t][k]:
                    queue.append((next_i, next_j, (k + 2) % 4, cur_dist + cost))

    return best


def solve_template(grid: GridType, costs: dict[str, DistanceType]) -> DistanceType:
    distances: list[list[int | None]] = [[0] * 4 for _ in range(4)]

    for i in range(3):
        for j in range(i + 1, 4):
            distances[i][j] = bfs(grid, i, j, costs)
            distances[j][i] = distances[i][j]

    return distances


def read_input() -> dict[str, tuple[GridType, GridType]]:
    from pathlib import Path

    rooms = {}

    with open(Path(__file__).resolve().parent.parent / "input.txt") as f:

        for _ in range(N_GRIDS):
            room_name = f.readline().split('"')[1]
            f.readline()

            template = []
            while (line := f.readline()) != "\n":
                template.append(list(line.strip()))

            room = []
            while (line := f.readline()) and line != "\n":
                room.append(list(line.strip()))

            rooms[room_name] = (template, room)
            f.readline()

    return rooms


def main():
    rooms = read_input()

    distances: list[dict[str, DistanceType]] = []

    for _ in range(RECURSION_DEPTH):
        d = {r: [[0] * 4 for _ in range(4)] for r in rooms}
        distances.append(d)

    base_distances = defaultdict(lambda: [[1] * 4 for _ in range(4)])
    for name, (template, mundane) in rooms.items():
        distances[0][name] = solve_template(mundane, base_distances)

    for i in range(1, RECURSION_DEPTH):
        for name, (template, mundane) in rooms.items():
            distances[i][name] = solve_template(template, distances[i - 1])

    print(distances[RECURSION_DEPTH - 1]["T"][3][1])


if __name__ == "__main__":
    main()
