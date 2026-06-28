# A1 — Parallel LU Decomposition (overview)

Owner team: 2020CS10390 (Harsha Vardhan), 2020CS10405, 2020CS10356.
Full report: `../../../col380_ass1_report.pdf`. Build/run details: project root `README.md`.

> The original submission `README.md` (compile/run commands) is kept untouched alongside
> this file.

## What this is
LU decomposition **PA = LU** with partial pivoting, in three flavours:

| File | Variant | Key idea |
|------|---------|----------|
| `seq_lud.cpp` | Sequential | Right-looking LU, baseline |
| `openmp_lud.cpp` | OpenMP | `reduction(mymax)` pivot search; `omp for` swaps + `collapse(2)` trailing update; serial outer `k` loop |
| `pthread_lud.cpp` | Pthreads | `ThreadData` chunks; 3 spawn/join kernels per `k` (swap / factor / trailing update) |
| `verify.cpp` | Verification | check-sum `Σ sqrt(Σ(PA−LU)²)`, expected < 1e-9 |
| `generate_random_matrix.cpp` | Input gen | random `A_<n>.mat` |

Matrices are `double**` (array of row pointers) so a pivot row swap is O(1).

## Build / run
```bash
bash compile.sh
bash run.sh G <n>                              # generate matrix
bash run.sh S ./data/A_<n>.mat <n>             # sequential
bash run.sh O ./data/A_<n>.mat <n> <t>         # OpenMP, t threads
bash run.sh P ./data/A_<n>.mat <n> <t>         # Pthreads, t threads
bash run.sh V <n> <pi> <A> <L> <U>             # verify
```
Outputs land in `./data/`; each binary prints its runtime in ms.
