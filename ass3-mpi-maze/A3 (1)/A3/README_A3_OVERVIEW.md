# A3 — MPI Maze Generation & Solving (overview)

Owner: 2020CS10390 and team. Full report: `../../../report.pdf`. Build/run details: project
root `README.md`.

> The original submission `README.md` (run commands) is kept untouched alongside this file.

## What this is
Generate a randomized acyclic 0/1 maze and solve it, both phases parallelised with **MPI**
(reference: 64×64 maze, 4 ranks, row-band decomposition).

| File | Role |
|------|------|
| `src/maze.cpp` | MPI driver: parse `-g`/`-s`, generate, `MPI_Barrier`, solve |
| `src/generator/mazegenerator.cpp` | Dispatch to BFS or Kruskal generator |
| `src/generator/bfs.cpp` | Parallel BFS generation; rank 0 sends start/end points; ranks exchange boundary-row visited info (`MPI_Send`/`Recv`); gather to rank 0 |
| `src/generator/kruskal.cpp` | Randomized spanning-tree (union–find) generation |
| `src/solver/mazesolver.cpp` | Dispatch to DFS or Dijkstra |
| `src/solver/dfs.cpp` | Recursive backtracking with path stack |
| `src/solver/dijkstra.cpp` | Priority-queue shortest path |

Generated mazes are written to `src/MAZE_BFS.txt` / `src/MAZE_KRUSKAL.txt`.

## Build / run
```bash
make                                          # mpic++ -> maze.out
mpirun -np 4 ./maze.out -g bfs     -s dfs
mpirun -np 4 ./maze.out -g bfs     -s dijkstra
mpirun -np 4 ./maze.out -g kruskal -s dfs
mpirun -np 4 ./maze.out -g kruskal -s dijkstra
```
The BFS generator hard-codes rank-specific neighbour exchanges for ranks 0–3, so use 4 ranks.
