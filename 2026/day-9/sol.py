import sys

DIRS = {'U': (-1, 0), 'D': (1, 0), 'L': (0, -1), 'R': (0, 1)}
OPP = {'U': 'D', 'D': 'U', 'L': 'R', 'R': 'L'}
SHAPE = {'|': 'UD', '-': 'LR', 'F': 'DR', '7': 'DL', 'L': 'UR', 'J': 'UL'}
COST = {'|': 2, '-': 3, 'F': 5, '7': 7, 'L': 11, 'J': 13}

grid = [line.rstrip('\n') for line in open(sys.argv[1] if len(sys.argv) > 1 else 'input.txt') if line.strip()]
H, W = len(grid), len(grid[0])

cand = [[None]*W for _ in range(H)]
for r in range(H):
    for c in range(W):
        ch = grid[r][c]
        if ch == '#':
            cand[r][c] = {None}
        elif ch == '.':
            cand[r][c] = set(SHAPE)
        else:
            cand[r][c] = {ch}

def get(r, c):
    return cand[r][c] if 0 <= r < H and 0 <= c < W else {None}

def conn(shape, d):
    return shape is not None and d in SHAPE[shape]

changed = True
while changed:
    changed = False
    for r in range(H):
        for c in range(W):
            if grid[r][c] == '#':
                continue
            for s in list(cand[r][c]):
                ok = True
                for d, (dr, dc) in DIRS.items():
                    nb = get(r + dr, c + dc)
                    if conn(s, d):
                        ok = any(conn(t, OPP[d]) for t in nb)
                    else:
                        ok = any(not conn(t, OPP[d]) for t in nb)
                    if not ok:
                        break
                if not ok:
                    cand[r][c].discard(s)
                    changed = True

total = 0
for r in range(H):
    for c in range(W):
        s = cand[r][c]
        if len(s) == 1:
            t = next(iter(s))
            if t is not None:
                total += COST[t] * (1 + r + 1000 * c)
print(total)