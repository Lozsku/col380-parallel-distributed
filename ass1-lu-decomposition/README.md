# A1 — Parallel LU Decomposition (Pthreads + OpenMP)

Team: Somisetty Harsha Vardhan (2020CS10390), Varada Vinay Bhaskar (2020CS10405),
Madaka Jaya Prakash (2020CS10356).

**Report:** `col380_ass1_report.pdf` (in this folder) — includes the strong-scaling timing
table for N = 500…8000 and 1…16 threads.

## Problem

Compute the LU decomposition **PA = LU** of an `n × n` matrix using **partial pivoting**,
implement it three ways (sequential, Pthreads, OpenMP), and verify the result is correct.

## What we did

We wrote the classic **right-looking LU with row pivoting**, looping over pivot columns
`k = 0…n-1`. Each step does:

1. **Pivot search** — find the row with the largest `|A[i][k]|` in column `k`, swap it to
   the pivot position, and record the swap in the permutation array `pi`.
2. **Row swaps** — swap the matching rows of `A` and the already-computed columns of `L`.
3. **Factor column** — `L[i][k] = A[i][k] / U[k][k]`, copy the pivot row into `U`.
4. **Trailing-submatrix update** — `A[i][j] -= L[i][k] * U[k][j]` for `i,j > k`. This is the
   `O(n^3)` hot spot and the main thing worth parallelising.

We store matrices as arrays of row pointers (`double**`), so a pivot row swap is an `O(1)`
pointer exchange instead of an `O(n)` copy. All allocations are freed explicitly.

### Parallelisation

- **OpenMP (`openmp_lud.cpp`)** — the pivot search uses a custom `reduction(mymax:…)` to
  find the column max. The per-`k` work runs inside one `#pragma omp parallel` region:
  A-row and L-row swaps use `#pragma omp for nowait` then a `#pragma omp barrier`; the
  column factorisation uses `#pragma omp for`; the trailing update uses
  `#pragma omp for collapse(2)`. The outer `k` loop stays serial because it is a true
  sequential dependence. Thread count is set with `omp_set_num_threads(t)`.
- **Pthreads (`pthread_lud.cpp`)** — a `ThreadData` struct carries each thread's row range.
  Three worker kernels are spawned and joined per `k`: `func1` (row/column swaps),
  `func2` (column factorisation + U copy), `func3` (trailing-submatrix update). Each thread
  gets a contiguous chunk of size `(n + t - 1) / t`.
- **Verification (`verify.cpp`)** — reconstructs `P·A` and `L·U` and reports the check-sum
  `Σ_i sqrt(Σ_j (PA − LU)²)`, which should be < 1e-9.

### Key files

In `COL380-main/2020CS10390_2020CS10405_2020CS10356/`:

| File | Role |
|------|------|
| `seq_lud.cpp` | Sequential baseline |
| `openmp_lud.cpp` | OpenMP version |
| `pthread_lud.cpp` | Pthreads version |
| `verify.cpp` | Correctness check (check-sum < 1e-9) |
| `generate_random_matrix.cpp` | Builds a random `A_<n>.mat` |
| `Makefile` / `compile.sh` / `run.sh` | Build + run helpers |

## Build & run

Needs `g++` with OpenMP and Pthreads (no special module).

```bash
cd "COL380-main/2020CS10390_2020CS10405_2020CS10356"
bash compile.sh                                # builds gen, seq_lud, openmp_lud, pthread_lud, verify

bash run.sh G <n>                              # generate random matrix -> ./data/A_<n>.mat
bash run.sh S ./data/A_<n>.mat <n>             # sequential LU
bash run.sh O ./data/A_<n>.mat <n> <t>         # OpenMP, t threads
bash run.sh P ./data/A_<n>.mat <n> <t>         # Pthreads, t threads
bash run.sh V <n> <pi.mat> <A.mat> <L.mat> <U.mat>   # verify (check-sum < 1e-9)
```

Outputs (`L`, `U`, `pi`) land in `./data/` (e.g. `L_openmp_<n>_<t>.mat`). Each binary prints
its wall-clock runtime in milliseconds.

## Expected output / results

- The verify step's check-sum should be < 1e-9 for a correct factorisation.
- The report shows speedup growing with thread count, but sub-linearly — the serial outer
  `k` loop plus per-step synchronisation cap how much the parallel sections can win.

## Notes

- `COL380-main.zip` is the original submission archive for this folder.
- The same LU sources are also mirrored under
  `../ass2-cuda-cnn/COL380-main (1)/COL380-main/A1/` (that snapshot was kept because it also
  carries our early A2 draft — see the A2 folder).
