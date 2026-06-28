# Compile Instructions

## Command to Compile File
To compile your C++ code, execute the following command in your terminal:

```bash
bash compile.sh
```

# Generating Random Matrix of size n x n 
Random Matrix generated is stored in ./data/A_n.mat

```bash
bash run.sh G <n>
```

# LU Decomposition Sequential Method
L,U,pi Matrix generated is stored at ./data/L_seq_n.mat , ./data/U_seq_n.mat , ./data/pi_seq_n.mat

```bash
bash run.sh S </path to A_n.mat> <n>
```

# LU Decomposition using openmp
L,U,pi Matrix generated is stored at ./data/L_openmp_n_t.mat , ./data/U_openmp_n_t.mat , ./data/pi_openmp_n_t.mat

```bash
bash run.sh O </path to A_n.mat> <n> <t>
```

# LU Decomposition using pthreads
L,U,pi Matrix generated is stored at ./data/L_pthred_n_t.mat , ./data/U_pthread_n_t.mat , ./data/pi_pthread_n_t.mat

```bash
bash run.sh P </path to A_n.mat> <n> <t>
```

# $L_{21}$ Verification
Check Sum generated should be very small typycally less than $10^{-9}$

```bash
bash run.sh V <n> </path to pi_n_t.mat> </path to A.mat> </path to L_n_t.mat> </path to U_n_t.mat>
```



