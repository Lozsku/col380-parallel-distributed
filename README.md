# COL380 — Parallel & Distributed Programming (IIT Delhi)

This folder holds my coursework for **COL380: Introduction to Parallel and Distributed
Programming** at IIT Delhi (CSE). I'm Somisetty Harsha Vardhan (entry no. 2020CS10390).

The three assignments were team work. My teammates for all of them were **Varada Vinay
Bhaskar (2020CS10405)** and **Madaka Jaya Prakash (2020CS10356)**.

## What the course was about

COL380 walks through the three main ways people write parallel code, one paradigm per
assignment. The point was to take a serial algorithm, find the parts that can run at the
same time, parallelise them with the right tool, and then actually measure whether it got
faster.

| Assignment | Topic | Paradigm |
|------------|-------|----------|
| **A1** | LU decomposition with partial pivoting | Pthreads + OpenMP (shared memory) |
| **A2** | CNN inference (LeNet-style) on MNIST digits | CUDA (GPU) |
| **A3** | Maze generation & solving | MPI (distributed memory) |

## What I built

- **A1 — Parallel LU decomposition.** A right-looking LU factorisation `PA = LU` with
  partial pivoting, written three ways: a sequential baseline, a Pthreads version, and an
  OpenMP version. We parallelised the pivot search, the row swaps, and the big
  `O(n^3)` trailing-submatrix update, then measured strong scaling for matrices from
  N = 500 up to 8000 across 1 to 16 threads.
  → `ass1-lu-decomposition/`

- **A2 — CUDA CNN on MNIST.** A LeNet-style convolutional network run on the GPU.
  We started from CPU reference implementations of the building blocks (convolution,
  pooling, ReLU/tanh, softmax), turned each into a CUDA kernel, assembled the full forward
  pass using pre-trained weights, and finally batched it with CUDA streams to overlap
  host↔device copies with compute.
  → `ass2-cuda-cnn/`

- **A3 — MPI maze generation & solving.** Generate a random acyclic maze and then solve it,
  both phases split across MPI ranks with a row-band decomposition. Two generators
  (parallel BFS and Kruskal) and two solvers (DFS and Dijkstra), coordinated with
  `MPI_Send`/`MPI_Recv` and an `MPI_Barrier` between the two phases.
  → `ass3-mpi-maze/`

## What I learned / skills

- **Shared-memory parallelism** with **Pthreads** (manual thread management, work ranges,
  spawn/join) and **OpenMP** (`parallel for`, `collapse`, custom `reduction`, barriers).
- **GPU programming with CUDA** — writing `__global__` kernels, managing device memory with
  `cudaMalloc`/`cudaMemcpy`, and overlapping transfer with compute using **CUDA streams**
  and `cudaMemcpyAsync`.
- **Distributed-memory parallelism with MPI** — domain decomposition, point-to-point
  messaging, boundary exchange between ranks, and collective synchronisation.
- **Parallel algorithm design** — spotting the serial dependence (e.g. the outer pivot loop
  in LU) versus what can run concurrently, and partitioning work to keep loads balanced.
- **Performance & speedup analysis** — timing runs, building strong-scaling tables, and
  reasoning about why speedup falls short of linear (synchronisation, memory traffic,
  serial fractions).

## Folder layout

```
col380-parallel-distributed/
├── README.md                  # this file
├── ass1-lu-decomposition/     # A1 — LU (Pthreads + OpenMP) + report + zips
├── ass2-cuda-cnn/             # A2 — CUDA CNN on MNIST + early draft snapshot + zip
└── ass3-mpi-maze/             # A3 — MPI maze gen/solve + report + zips
```

Each assignment folder has its own `README.md` with the problem statement, our approach,
and exact build/run commands. The `.zip` files are the original submission archives kept
next to their extracted copies. The `__MACOSX/` and `.DS_Store` entries are macOS packaging
artefacts and can be ignored.
