# A3 — MPI Maze Generation & Solving

Team: Somisetty Harsha Vardhan (2020CS10390), Varada Vinay Bhaskar (2020CS10405),
Madaka Jaya Prakash (2020CS10356).

**Report:** `report.pdf` (in this folder). Code is in `A3 (1)/A3/`.

## Problem

Generate a randomized acyclic 0/1 maze and then solve it (find a path), with **both phases
parallelised across MPI processes**. The reference run is a 64×64 maze across 4 ranks.

## What we did

`src/maze.cpp` is the MPI driver: it parses `-g <generator> -s <solver>`, calls
`mazegenerator(type)`, drops an `MPI_Barrier` to separate the two phases, then calls
`mazesolver(type, file)`.

### Generation (`src/generator/`)

- **BFS (`bfs.cpp`)** — the grid is split row-wise across ranks. Rank 0 picks random
  boundary start/end points and `MPI_Send`s them to the others. Each rank runs BFS on its
  own row-band, and neighbours exchange their boundary-row "visited" info with
  `MPI_Send`/`MPI_Recv` so no cross-band cycles form. Local sub-mazes are gathered back to
  rank 0 and stitched into the full maze, written to `src/MAZE_BFS.txt`.
- **Kruskal (`kruskal.cpp`)** — a randomized spanning-tree (union–find) generator; output
  written to `src/MAZE_KRUSKAL.txt`.
- `mazegenerator.cpp` dispatches to either (`mazegenerator_bfs(64,64)` /
  `mazegenerator_kruskal(64,64)`).

### Solving (`src/solver/`)

- `mazesolver.cpp` dispatches to **DFS** (`dfs.cpp`, recursive backtracking with a path
  stack) or **Dijkstra** (`dijkstra.cpp`, priority-queue shortest path). Each rank solves
  its local band and the partial paths are gathered to rank 0.

## Build & run

Needs an MPI toolchain (`mpic++` / `mpirun`).

```bash
cd "A3 (1)/A3"
make                                          # mpic++ -> maze.out

mpirun -np 4 ./maze.out -g bfs     -s dfs
mpirun -np 4 ./maze.out -g bfs     -s dijkstra
mpirun -np 4 ./maze.out -g kruskal -s dfs
mpirun -np 4 ./maze.out -g kruskal -s dijkstra
```

## Expected output / results

- Each run writes the generated maze into `src/` (`MAZE_BFS.txt` / `MAZE_KRUSKAL.txt`) and
  reports a solved path from start to end.
- The report covers correctness of the four generator/solver combinations and the timing of
  the parallel generation phase.

## Notes

- The BFS generator hard-codes the rank-specific neighbour exchanges for ranks 0–3, so it
  expects **4 ranks**.
- `A3 (1).zip` and `A3.zip` are the original submission archives (the bare `A3.zip` is an
  earlier copy of the same submission).
- `.o` object files and `maze.out` are prebuilt artefacts left in the tree; a fresh `make`
  rebuilds them.
