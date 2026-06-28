#include <bits/stdc++.h>
using namespace std;

void convolution(float* input, float* kernel, float* output, int input_size, int output_size, int kernel_size) {
    for (int i = 0; i < output_size; i++) {
        for (int j = 0; j < output_size; j++) {
            for (int k = 0; k < kernel_size; k++) {
                for (int l = 0; l < kernel_size; l++) {
                    output[i * output_size + j] += input[(i + k) * input_size + (j + l)] * kernel[k * kernel_size + l];
                }
            }
        }
    }
}

void convolution_with_padding(float* input, float* kernel, float* output, int input_size, int output_size, int kernel_size, int padding) {
    int padded_input_size = input_size + 2 * padding;

    for (int i = 0; i < output_size; i++) {
        for (int j = 0; j < output_size; j++) {
            for (int k = 0; k < kernel_size; k++) {
                for (int l = 0; l < kernel_size; l++) {
                    int input_row = i + k - padding;
                    int input_col = j + l - padding;
                    if (input_row >= 0 && input_row < padded_input_size && input_col >= 0 && input_col < padded_input_size) {
                        output[i * output_size + j] += input[input_row * padded_input_size + input_col] * kernel[k * kernel_size + l];
                    }
                }
            }
        }
    }
}

void convolution_with_padding(float* input, float* kernel, float* output, int input_size, int output_size, int kernel_size) {
    int padding = (kernel_size - 1) / 2;
    int padded_input_size = input_size + 2 * padding;

    for (int i = 0; i < output_size; i++) {
        for (int j = 0; j < output_size; j++) {
            for (int k = 0; k < kernel_size; k++) {
                for (int l = 0; l < kernel_size; l++) {
                    int input_row = i + k - padding;
                    int input_col = j + l - padding;
                    if (input_row >= 0 && input_row < padded_input_size && input_col >= 0 && input_col < padded_input_size) {
                        output[i * output_size + j] += input[input_row * padded_input_size + input_col] * kernel[k * kernel_size + l];
                    }
                }
            }
        }
    }
}

float relu(float x) {
    return std::max(0.0f, x);
}

float tanh(float x) {
    return std::tanh(x);
}



void max_pooling(float* input, float* output, int input_size, int output_size) {
    int stride = input_size / output_size;
    for (int i = 0; i < output_size; ++i) {
        for (int j = 0; j < output_size; ++j) {
            float max_val = input[i * stride * input_size + j * stride];
            for (int m = 0; m < stride; ++m) {
                for (int n = 0; n < stride; ++n) {
                    max_val = std::max(max_val, input[(i * stride + m) * input_size + j * stride + n]);
                }
            }
            output[i * output_size + j] = max_val;
        }
    }
}


void avg_pooling(float* input, float* output, int input_size, int output_size) {
    int stride = input_size / output_size;
    for (int i = 0; i < output_size; ++i) {
        for (int j = 0; j < output_size; ++j) {
            float sum = 0.0f;
            for (int m = 0; m < stride; ++m) {
                for (int n = 0; n < stride; ++n) {
                    sum += input[(i * stride + m) * input_size + j * stride + n];
                }
            }
            output[i * output_size + j] = sum / (stride * stride);
        }
    }
}

void softmax(float* input, int size) {
    float max_val = *std::max_element(input, input + size);
    float sum = 0.0f;
    for (int i = 0; i < size; ++i) {
        input[i] = std::exp(input[i] - max_val);
        sum += input[i];
    }
    for (int i = 0; i < size; ++i) {
        input[i] /= sum;
    }
}

void sigmoid(float* input, int size) {
    for (int i = 0; i < size; ++i) {
        input[i] = 1 / (1 + std::exp(-input[i]));
    }
}


int main() {
    int input_size = 28;
    int kernel_size = 5;
    int output_size_conv = input_size - kernel_size + 1;
    
    float* input = static_cast<float*>(malloc(input_size * input_size * sizeof(float)));
    float* kernel = static_cast<float*>(malloc(kernel_size * kernel_size * sizeof(float)));
    for (int i = 0; i < input_size * input_size; ++i) {
        input[i] = static_cast<float>(rand()) / RAND_MAX;
    }
    for (int i = 0; i < kernel_size * kernel_size; ++i) {
        kernel[i] = static_cast<float>(rand()) / RAND_MAX;
    }

    float* output_conv = static_cast<float*>(malloc(output_size_conv * output_size_conv * sizeof(float)));

    convolution(input, kernel, output_conv, input_size, output_size_conv, kernel_size);
    std::cout << "Convolution output:" << std::endl;
    for (int i = 0; i < output_size_conv; ++i) {
        for (int j = 0; j < output_size_conv; ++j) {
            std::cout << output_conv[i * output_size_conv + j] << " ";
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;
    free(input);
    free(kernel);
    free(output_conv);
    return 0;
}