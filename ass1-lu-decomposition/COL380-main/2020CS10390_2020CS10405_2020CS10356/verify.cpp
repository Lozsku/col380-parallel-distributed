#include <iostream>
#include <bits/stdc++.h>
#include <fstream>
#include <iomanip> // Include this header for setprecision

using namespace std;

double** generate2dmatrix(int n){
    double** matrix = new double*[n]; // Use new for dynamic memory allocation
    for(int i = 0; i < n; i++){
        matrix[i] = new double[n];
    }
    return matrix;
}

int* generate1dmatrix(int n){
    int* matrix = new int[n]; // Use new for dynamic memory allocation
    return matrix;
}

void clear2dmatrix(double** matrix, int n){
    for(int i = 0; i < n; i++){
        delete[] matrix[i]; // Use delete[] for dynamic memory deallocation
    }
    delete[] matrix;
}

void clear1dmatrix(int* pi){
    delete[] pi; // Use delete[] for dynamic memory deallocation
}

void verify(int* pi, double** A, double** L, double** U, int n){
    double** P = generate2dmatrix(n);
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            P[i][j] = 0;
        }
        P[i][pi[i]] = 1;
    }

    double** mult1 = generate2dmatrix(n);
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            for(int k = 0; k < n; k++){
                mult1[i][j] += P[i][k] * A[k][j];
            }
        }
    }

    double** mult2 = generate2dmatrix(n);
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            for(int k = 0; k < n; k++){
                mult2[i][j] += L[i][k] * U[k][j];
            }
        }
    }

    double gsum = 0;
    for(int i = 0; i < n; i++){
        double sum = 0;
        for(int j = 0; j < n; j++){
            sum += (mult1[i][j] - mult2[i][j]) * (mult1[i][j] - mult2[i][j]);
        }
        gsum += sqrt(sum);
    }

    clear2dmatrix(P, n);
    clear2dmatrix(mult1, n);
    clear2dmatrix(mult2, n);

    cout << "Check sum: "<< gsum << endl; // Set precision for output
}

int main(int argc, char *argv[]){
    if(argc < 6){
        cerr << "Usage: " << argv[0] << " <matrix_size> <permutation_vector_file> <matrix_A_file> <matrix_L_file> <matrix_U_file>" << endl;
        return 1;
    }

    int n = stoi(argv[1]);
    ifstream inputpi(argv[2]);
    int* pi = generate1dmatrix(n);
    for(int i = 0; i < n; i++){
        inputpi >> pi[i];
    }
    inputpi.close();

    ifstream inputA(argv[3]);
    double** A = generate2dmatrix(n);
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            inputA >> A[i][j];
        }
    }
    inputA.close();

    ifstream inputL(argv[4]);
    double** L = generate2dmatrix(n);
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            inputL >> L[i][j];
        }
    }
    inputL.close();

    ifstream inputU(argv[5]);
    double** U = generate2dmatrix(n);
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            inputU >> U[i][j];
        }
    }
    inputU.close();

    verify(pi, A, L, U, n);

    clear1dmatrix(pi);
    clear2dmatrix(A, n);
    clear2dmatrix(L, n);
    clear2dmatrix(U, n);

    return 0;
}
