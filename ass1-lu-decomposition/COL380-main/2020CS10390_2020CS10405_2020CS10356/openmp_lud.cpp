#include <bits/stdc++.h>
#include <chrono>
#include <omp.h>
using namespace std;

int max_d(double d1,double d2){
    return (d1>d2)?d1:d2;
}
#pragma omp declare reduction(mymax:double:omp_out = max_d(omp_out,omp_in)) initializer(omp_priv = 0.0)


double** generate2dmatrix(int n){
    double** matrix;
    matrix = (double**)malloc(n*sizeof(double));
    for(int i=0;i<n;i++){
        matrix[i] = (double*)malloc(n*sizeof(double));
    }
    return matrix;
}

void clear2dmatrix(double** matrix,int n){
    for(int i=0;i<n;i++){
        free(matrix[i]);
    }
    free(matrix);
}

void clear1dmatrix(int* pi){
    free(pi);
}

int* generate1dmatrix(int n){
    int* matrix;
    matrix = (int*)malloc(n*sizeof(int));
    return matrix;
}

void initiateL(double** L,int n){
    for(int i=0;i<n;i++){
        for(int j=i;j<n;j++){
            if(i==j)L[i][j]=1.0;
            else L[i][j]=0.0;
        }
    }
}

void initiateU(double** U,int n){
    for(int i=0;i<n;i++){
        for(int j=0;j<i;j++){
            U[i][j]=0.0;
        }
    }
}

void initiateA(double** A,int n,string filename){
    ifstream input(filename);
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            input>>A[i][j];
        }
    }
    input.close();
}

void output2dmatrix(double** A,int n,string filename){
    ofstream output(filename);
    output << fixed << setprecision(20);
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            output<<A[i][j]<<" ";
        }
        output<<"\n";
    }
    output.close();
}

void output1dmatrix(int* pi,int n,string filename){
    ofstream output(filename);
    for(int i=0;i<n;i++){
        output<<pi[i]<<" ";
    }
    output<<"\n";
    output.close();
}

void initiatepi(int* pi,int n){
    for(int i=0;i<n;i++){
        pi[i]=i;
    }
}


int main (int argc, char *argv[]) 
{
    int n = stoi(argv[2]);
    int t = stoi(argv[3]);
    string filename = argv[1];
    omp_set_num_threads(t);

    double** A;
    double** L;
    double** U;
    int* pi;

    A = generate2dmatrix(n);
    L = generate2dmatrix(n);
    U = generate2dmatrix(n);
    pi = generate1dmatrix(n);
    double** original_matrix  = generate2dmatrix(n);

    initiateA(A,n,filename);
    initiateL(L,n);
    initiateU(U,n);
    initiatepi(pi,n);

    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            original_matrix[i][j]=A[i][j];
        }
    }


    auto start = std::chrono::steady_clock::now();
    
    for (int k = 0; k < n; ++k) {
        double max_val = 0.0;
        int k_prime = k;

        #pragma omp reduction (mymax:max_val)
        {
            for (int i = k; i < n; ++i) {
                if (std::abs(A[i][k]) > max_val) {
                    max_val = std::abs(A[i][k]);
                    k_prime = i;
                }
            }
        }
        if (max_val == 0.0) {
            std::cerr << "Error: Singular matrix" << std::endl;
            return 1;
        }
        
        std::swap(pi[k], pi[k_prime]);
        
        #pragma omp parallel
        {
            #pragma omp for nowait
            for(int i=0;i<n;i++){
                std::swap(A[k][i],A[k_prime][i]);
            }

            #pragma omp for nowait
            for (int i = 0; i < k; i++) {
                std::swap(L[k][i], L[k_prime][i]);
            }

            #pragma omp barrier

            U[k][k] = A[k][k];

            #pragma omp for
            for (int i = k + 1; i < n; ++i) {
                L[i][k] = A[i][k] / U[k][k];
                U[k][i] = A[k][i];
            }

            #pragma omp for collapse(2)
            for (int i = k + 1; i < n; ++i) {
                for (int j = k + 1; j < n; ++j) {
                    A[i][j] -= L[i][k] * U[k][j];
                }
            }
        }
    }

    auto end = std::chrono::steady_clock::now();

    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    std::cout << "Time taken: " << duration.count() << " milliseconds" << std::endl;

    output2dmatrix(L,n,"./data/L_openmp_"+to_string(n)+"_"+to_string(t)+".mat");
    output2dmatrix(U,n,"./data/U_openmp_"+to_string(n)+"_"+to_string(t)+".mat");
    output1dmatrix(pi,n,"./data/pi_openmp_"+to_string(n)+"_"+to_string(t)+".mat");

    clear2dmatrix(A,n);
    clear2dmatrix(L,n);
    clear2dmatrix(U,n);
    clear1dmatrix(pi);

    return 0;
}
