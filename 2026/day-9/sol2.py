import sys
from ortools.sat.python import cp_model

SHAPE = {'|': 'UD', '-': 'LR', 'F': 'DR', '7': 'DL', 'L': 'UR', 'J': 'UL'}
COST = {'|': 2, '-': 3, 'F': 5, '7': 7, 'L': 11, 'J': 13}
D = {'U': (-1, 0), 'D': (1, 0), 'L': (0, -1), 'R': (0, 1)}
OP = {'U': 'D', 'D': 'U', 'L': 'R', 'R': 'L'}

grid = [l.rstrip('\n') for l in open(sys.argv[1]) if l.strip()]
H, W = len(grid), len(grid[0])


def allows(r, c, d):
    ch = grid[r][c]
    return ch != '#' and (ch == '.' or d in SHAPE[ch])


# index every non-obstruction cell as a node
idx = {}
for r in range(H):
    for c in range(W):
        if grid[r][c] != '#':
            idx[(r, c)] = len(idx)

m = cp_model.CpModel()
arcs = []
lit = {}  # (r, c, direction) -> boolean "this cell connects in that direction"

for (r, c), i in idx.items():
    for d in 'DR':  # each undirected edge handled once
        dr, dc = D[d]
        rr, cc = r + dr, c + dc
        if (rr, cc) in idx and allows(r, c, d) and allows(rr, cc, OP[d]):
            f = m.NewBoolVar('')   # arc (r,c) -> (rr,cc)
            b = m.NewBoolVar('')   # arc (rr,cc) -> (r,c)
            e = m.NewBoolVar('')   # undirected edge used
            m.Add(f + b == e)
            arcs.append((i, idx[(rr, cc)], f))
            arcs.append((idx[(rr, cc)], i, b))
            lit[(r, c, d)] = e
            lit[(rr, cc, OP[d])] = e

# every node is visited exactly once in a single cycle
m.AddCircuit(arcs)

s = cp_model.CpSolver()
s.parameters.num_workers = 8
s.parameters.max_time_in_seconds = float(sys.argv[2]) if len(sys.argv) > 2 else 250
st = s.Solve(m)
print(s.StatusName(st), file=sys.stderr)

if st in (cp_model.OPTIMAL, cp_model.FEASIBLE):
    total = 0
    out = []
    for r in range(H):
        row = ''
        for c in range(W):
            if grid[r][c] == '#':
                row += '#'
                continue
            ds = ''.join(d for d in 'UDLR' if (r, c, d) in lit and s.Value(lit[(r, c, d)]))
            sh = next(k for k, v in SHAPE.items() if set(v) == set(ds))
            row += sh
            total += COST[sh] * (1 + r + 1000 * c)
        out.append(row)
    open('sol.txt', 'w').write('\n'.join(out))  # repaired board
    print(total)