# A2 — CUDA CNN Inference on MNIST (LeNet-style)

Team: Somisetty Harsha Vardhan (2020CS10390), Varada Vinay Bhaskar (2020CS10405),
Madaka Jaya Prakash (2020CS10356).

The graded submission is in `A2/A2/`. An earlier draft (CPU + a basic CUDA conv kernel)
is in `COL380-main (1)/COL380-main/A2/`.

## Problem

Implement the building blocks of a convolutional neural network on the GPU with CUDA, then
run a full forward pass of a **LeNet-style network on MNIST** (28×28 grayscale digits) using
pre-trained weights.

## What we did

The work is split into four subtasks (`A2/A2/src/`):

- **`assignment2_subtask1.cu` — CPU reference.** Plain host versions of four primitives,
  picked by a leading argument: `1` convolution (with padding `P`), `2` activations
  (`0` ReLU / `1` tanh), `3` pooling (`0` max / `1` average), `4` vector ops
  (`0` sigmoid / `1` softmax).
- **`assignment2_subtask2.cu` — CUDA primitives.** Each primitive becomes a `__global__`
  kernel (`convolutionKernel`, `convolutionPaddingKernel`, `maxpoolingKernel`,
  `avgpoolingKernel`, `reluKernel`, `tanhKernel`, `sigmoidKernel`, `softmaxKernel`) wrapped
  by a host launcher doing `cudaMalloc`/`cudaMemcpy`/launch/copy-back. Same CLI as subtask 1.
- **`assignment2_subtask3.cu` — full CNN forward pass.** Loads weights from
  `trained_weights/{conv1,conv2,fc1,fc2}.txt` and runs:
  conv 28→24 (1→20 ch) → maxpool 24→12 → conv 12→8 (20→50 ch) → maxpool 8→4 →
  fc-as-conv 4→1 (50→500) → ReLU → fc-as-conv 1→1 (500→10) → softmax over 10 classes.
  The fully-connected layers are written as 1×1 / 4×4 convolutions. Reads `pre-proc-img/`,
  writes per-image class probabilities to `output/`.
- **`assignment2_subtask4.cu` — batched inference with CUDA streams.** Same network as
  subtask 3 but over many images, with two paths chosen by an argument: `0` serial
  (`nostreamscode`) and `1` streamed (`streamscode`). The streamed path uses several
  `cudaStreamCreate` streams plus `cudaMemcpyAsync` to overlap host↔device copies with
  compute (round-robin `streams[ctr % num_streams]`).

`preprocess.py` (OpenCV) resizes each `img/*.png` to 28×28, normalises to `[0,1]`, and dumps
a flat text file into `pre-proc-img/`.

## Build & run

Needs the cluster's CUDA module and `nvcc`.

```bash
cd A2/A2
module load compiler/cuda          # the in-repo README pins compiler/cuda/9.2/compilervars
make                               # builds subtask1..4; subtask3/4 also run preprocess.py

./subtask1 <task> ...              # CPU primitive (task = 1 conv | 2 act | 3 pool | 4 vec)
./subtask2 <task> ...              # CUDA primitive (same CLI)
./subtask3                         # full CNN on img/, output -> output/
./subtask4 <0|1>                   # batched CNN: 0 = no streams, 1 = with streams
```

## Expected output / results

- Subtask 3 writes a softmax distribution over the 10 digit classes per image into
  `output/`; the highest-probability class is the predicted digit.
- Subtask 4's streamed path (`1`) should beat the serial path (`0`) on a batch by hiding
  PCIe transfer time behind kernel execution.

## Notes

- `COL380-main (1).zip` is the original archive of the `COL380-main (1)` snapshot. That
  snapshot holds both our A1 LU sources (mirrored from A1) and the **early A2 draft** under
  `COL380-main/A2/` — `parta.cpp` is a CPU conv/pool/activation implementation and
  `partb.cu` is a basic CUDA convolution kernel. The graded A2 is the `A2/A2/` folder.
- `trained_weights/` holds the pre-trained network weights (largest is `fc1.txt`, ~3.7 MB).
