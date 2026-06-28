#include <bits/stdc++.h>
#include <chrono>
using namespace std;

#define Tx 2
#define Ty 2

__global__ void convolutionKernel(float* input, float* output, float* kernel, int input_size, int output_size, int kernel_size) {
    int col = blockIdx.x * blockDim.x + threadIdx.x;
    int row = blockIdx.y * blockDim.y + threadIdx.y;
    int out_index = row * output_size + col;

    float result = 0.0f;

    for (int i = 0; i < kernel_size; ++i) {
        for (int j = 0; j < kernel_size; ++j) {
            int input_row = row + i;
            int input_col = col + j;
            if (input_row < input_size && input_col < input_size) {
                result += input[input_row * input_size + input_col] * kernel[i * kernel_size + j];
            }
        }
    }
    output[out_index] = result;
}

__global__ void convolutionWithPaddingKernel(float* input, float* output, float* kernel, int input_size, int output_size, int kernel_size,int padding) {
    int padded_input_size = input_size + 2 * padding;
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    int j = blockIdx.y * blockDim.y + threadIdx.y;
    if (i < output_size && j < output_size) {
        float result = 0.0f;
        for (int k = 0; k < kernel_size; k++) {
            for (int l = 0; l < kernel_size; l++) {
                int input_row = i + k - padding;
                int input_col = j + l - padding;
                if (input_row >= 0 && input_row < padded_input_size && input_col >= 0 && input_col < padded_input_size) {
                    result += input[input_row * padded_input_size + input_col] * kernel[k * kernel_size + l];
                }
            }
        }
        output[i * output_size + j] = result;
    }
    
}

__global__ void max_pooling_kernel(float* input, float* output, int input_size, int output_size) {
    int stride = input_size / output_size;
    int row = blockIdx.x * blockDim.x + threadIdx.x;
    int col = blockIdx.y * blockDim.y + threadIdx.y;
    
    if (row < output_size && col < output_size) {
        float max_val = input[row * stride * input_size + col * stride];
        for (int m = 0; m < stride; ++m) {
            for (int n = 0; n < stride; ++n) {
                max_val = std::max(max_val , input[(row * stride + m) * input_size + col * stride + n]);
            }
        }
        output[row * output_size + col] = max_val;
    }
}

__global__ void avg_pooling_kernel(float* input, float* output, int input_size, int output_size) {
    int stride = input_size / output_size;
    int row = blockIdx.x * blockDim.x + threadIdx.x;
    int col = blockIdx.y * blockDim.y + threadIdx.y;
    
    if (row < output_size && col < output_size) {
        float sum = 0.0f;
        for (int m = 0; m < stride; ++m) {
            for (int n = 0; n < stride; ++n) {
                sum += input[(row * stride + m) * input_size + col * stride + n];
            }
        }
        output[row * output_size + col] = sum / (stride * stride);
    }
}


void convolution(float* input, float* output, float* kernel, int input_size,int output_size, int kernel_size) {
    
    float *d_input, *d_output, *d_kernel;
    cudaMalloc(&d_input, input_size * input_size * sizeof(float));
    cudaMalloc(&d_output, output_size * output_size * sizeof(float));
    cudaMalloc(&d_kernel, kernel_size * kernel_size * sizeof(float));

   
    cudaMemcpy(d_input, input, input_size * input_size * sizeof(float), cudaMemcpyHostToDevice);
    cudaMemcpy(d_kernel, kernel, kernel_size * kernel_size * sizeof(float), cudaMemcpyHostToDevice);

    // Define grid and block dimensions
    dim3 threadsPerBlock(Tx, Ty);
    dim3 numBlocks((output_size + threadsPerBlock.x - 1) / threadsPerBlock.x, (output_size + threadsPerBlock.y - 1) / threadsPerBlock.y);
    
    convolutionKernel<<<numBlocks, threadsPerBlock>>>(d_input, d_output, d_kernel, input_size,output_size, kernel_size);
    
    cudaMemcpy(output, d_output, output_size * output_size * sizeof(float), cudaMemcpyDeviceToHost);
    cudaFree(d_input);
    cudaFree(d_output);
    cudaFree(d_kernel);
}



void convolution_with_padding(float* input, float* output, float* kernel, int input_size,int output_size, int kernel_size) {
    
    int padding = (kernel_size - 1) / 2;
    int padded_input_size = input_size + 2 * padding;
    float *d_input, *d_output, *d_kernel;
    cudaMalloc(&d_input, padded_input_size * padded_input_size * sizeof(float));
    cudaMalloc(&d_kernel, kernel_size * kernel_size * sizeof(float));
    cudaMalloc(&d_output, output_size * output_size * sizeof(float));

    cudaMemcpy(d_input, input, padded_input_size * padded_input_size * sizeof(float), cudaMemcpyHostToDevice);
    cudaMemcpy(d_kernel, kernel, kernel_size * kernel_size * sizeof(float), cudaMemcpyHostToDevice);

    // Define grid and block dimensions
    dim3 threadsPerBlock(Tx, Ty);
    dim3 numBlocks((output_size + threadsPerBlock.x - 1) / threadsPerBlock.x, (output_size + threadsPerBlock.y - 1) / threadsPerBlock.y);
    
    convolutionWithPaddingKernel<<<numBlocks, threadsPerBlock>>>(d_input, d_output, d_kernel, input_size,output_size, kernel_size,padding);
    
    cudaMemcpy(output, d_output, output_size * output_size * sizeof(float), cudaMemcpyDeviceToHost);
    cudaFree(d_input);
    cudaFree(d_output);
    cudaFree(d_kernel);
}


void max_pooling(float* input, float* output, int input_size, int output_size) {
    int stride = input_size / output_size;
    float *d_input, *d_output;
    cudaMalloc(&d_input, input_size * input_size * sizeof(float));
    cudaMalloc(&d_output, output_size * output_size * sizeof(float));

    cudaMemcpy(d_input, input, input_size * input_size * sizeof(float), cudaMemcpyHostToDevice);

    dim3 threadsPerBlock(Tx, Tx);
    dim3 numBlocks((output_size + threadsPerBlock.x - 1) / threadsPerBlock.x, (output_size + threadsPerBlock.y - 1) / threadsPerBlock.y);

    max_pooling_kernel<<<numBlocks, threadsPerBlock>>>(d_input, d_output, input_size, output_size);

    cudaMemcpy(output, d_output, output_size * output_size * sizeof(float), cudaMemcpyDeviceToHost);
    cudaFree(d_input);
    cudaFree(d_output);
}

void avg_pooling(float* input, float* output, int input_size, int output_size) {
    int stride = input_size / output_size;
    float *d_input, *d_output;
    cudaMalloc(&d_input, input_size * input_size * sizeof(float));
    cudaMalloc(&d_output, output_size * output_size * sizeof(float));

    cudaMemcpy(d_input, input, input_size * input_size * sizeof(float), cudaMemcpyHostToDevice);

    dim3 threadsPerBlock(Tx, Tx);
    dim3 numBlocks((output_size + threadsPerBlock.x - 1) / threadsPerBlock.x, (output_size + threadsPerBlock.y - 1) / threadsPerBlock.y);

    avg_pooling_kernel<<<numBlocks, threadsPerBlock>>>(d_input, d_output, input_size, output_size);

    cudaMemcpy(output, d_output, output_size * output_size * sizeof(float), cudaMemcpyDeviceToHost);

    cudaFree(d_input);
    cudaFree(d_output);
}

void softmax(){
    
}

void sigmoid(){
    
}

void printMatrix(float* matrix, int size) {
    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            std::cout << matrix[i * size + j] << " ";
        }
        std::cout << std::endl;
    }
}

int main() {
    int input_size = 10;
    int kernel_size = 3;
    int output_size = input_size-kernel_size+1;

    float* input = (float*)malloc(input_size * input_size * sizeof(float));
    float* kernel = (float*)malloc(kernel_size * kernel_size * sizeof(float));

    srand(time(NULL));
    for (int i = 0; i < input_size * input_size; ++i) {
        input[i] = static_cast<float>(rand()) / RAND_MAX;
    }

    for (int i = 0; i < kernel_size * kernel_size; ++i) {
        kernel[i] = static_cast<float>(rand()) / RAND_MAX;
    }

    float* output = (float*)malloc(output_size * output_size * sizeof(float));
    auto start = std::chrono::high_resolution_clock::now();
    convolution(input, output, kernel, input_size,output_size,kernel_size);
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    std::cout << "Execution time: " << duration.count() << " milliseconds" << std::endl;

    //printMatrix(output, output_size);

    free(input);
    free(kernel);
    free(output);

    return 0;
}
