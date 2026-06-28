# A2 — CUDA CNN Inference (overview)

Owner: 2020CS10390 and team. Build/run details: project root `README.md`.

> The original submission `README.md` (CLI per subtask) is kept untouched alongside this
> file.

## What this is
CUDA implementation of CNN primitives, scaled up to full **LeNet-style forward-pass
inference on MNIST** (28×28 digits) with pre-trained weights in `trained_weights/`.

| File | Role |
|------|------|
| `src/assignment2_subtask1.cu` | CPU reference: conv / activations (ReLU,tanh) / pooling (max,avg) / sigmoid,softmax |
| `src/assignment2_subtask2.cu` | Same primitives as CUDA `__global__` kernels |
| `src/assignment2_subtask3.cu` | Full CNN forward pass: conv→pool→conv→pool→fc→ReLU→fc→softmax (10 classes) |
| `src/assignment2_subtask4.cu` | Batched inference; `0` serial vs `1` CUDA streams (`cudaMemcpyAsync` overlap) |
| `preprocess.py` | OpenCV: resize→28×28, /255, dump flat text to `pre-proc-img/` |

Network shape (subtask 3/4): conv 28→24 (1→20 ch) → maxpool 24→12 →
conv 12→8 (20→50 ch) → maxpool 8→4 → fc-as-conv 4→1 (50→500) → ReLU →
fc-as-conv 1→1 (500→10) → softmax.

## Build / run
```bash
module load compiler/cuda      # in-repo README pins compiler/cuda/9.2/compilervars
make                           # subtask1..4 (3 & 4 also run preprocess.py)
./subtask1 <task> ...          # CPU primitive
./subtask2 <task> ...          # CUDA primitive
./subtask3                     # full CNN, img/ -> output/
./subtask4 <0|1>               # batched: 0 no-streams, 1 streams
```
