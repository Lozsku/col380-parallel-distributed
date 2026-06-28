#include <bits/stdc++.h>
#include <chrono>
#include <pthread.h>
using namespace std;


struct ThreadData{
    int thread_id;
    int n;
    int chunk_size1;
    int chunk_size2;
    double **A;
    double **L;
    double **U;
    int k;
    int k_prime;
};

void* func1(void* args){
    ThreadData* data = (ThreadData*)args;
    int start_row1 = (data->thread_id) * data->chunk_size1;
    int end_row1 = min((data->thread_id + 1) * data->chunk_size1, data->n);
    int start_row2 = (data->thread_id) * data->chunk_size2;
    int end_row2 = min((data->thread_id+1) * data->chunk_size2,data->k);
    for (int i = start_row1; i < end_row1;i++) {
        swap(data->A[data->k][i], data->A[data->k_prime][i]);
    }
    for(int i = start_row2; i < end_row2; i++){
        swap(data->L[data->k][i],data->L[data->k_prime][i]);
    }
    pthread_exit(NULL);
}


void* func2(void* args){
    ThreadData* data = (ThreadData*)args;
    int start_row1 = (data->thread_id)*data->chunk_size1 + data->k + 1;
    int end_row1 =  min((data->thread_id + 1) * data->chunk_size1 + data->k + 1, data->n);
    for(int i=start_row1;i<end_row1;i++){
        data->L[i][data->k] = data->A[i][data->k]/data->U[data->k][data->k];
        data->U[data->k][i] = data->A[data->k][i];
    }
    pthread_exit(NULL);
}

void* func3(void* args){
    ThreadData* data = (ThreadData*) args;
    int start_row1 = (data->thread_id)*data->chunk_size1 + data->k + 1;
    int end_row1 =  min((data->thread_id + 1) * data->chunk_size1 + data->k + 1, data->n);
    for(int i=start_row1 ; i < end_row1 ; i++){
        for(int j=data->k;j<data->n;j++){
            data->A[i][j] -= data->L[i][data->k]*data->U[data->k][j];
        }
    }
    pthread_exit(NULL);
}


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
    string filename = argv[1];
    int t = stoi(argv[3]);

    pthread_t threads[t];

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
        
        for (int i = k; i < n; ++i) {
            if (std::abs(A[i][k]) > max_val) {
                max_val = std::abs(A[i][k]);
                k_prime = i;
            }
        }
        
        if (max_val == 0.0) {
            std::cerr << "Error: Singular matrix" << std::endl;
            return 1;
        }
        
        std::swap(pi[k], pi[k_prime]);
        
        vector<ThreadData> thread_data(t);
        int chunk_size2 = (k+t-1)/t;

        for (int i = 0; i < t; i++) {
            thread_data[i].thread_id = i;
            thread_data[i].chunk_size1 = (n+t-1)/t;
            thread_data[i].chunk_size2 = (k+t-1)/t;
            thread_data[i].n = n;
            thread_data[i].A = A;
            thread_data[i].k = k;
            thread_data[i].L = L;
            thread_data[i].k_prime = k_prime;
            pthread_create(&threads[i], NULL, func1, (void*)&thread_data[i]);
        }

        for(int i=0;i<t;i++){
            pthread_join(threads[i], NULL); 
        }

        U[k][k] = A[k][k];

        for(int i=0;i<t;i++){
            thread_data[i].thread_id = i;
            thread_data[i].chunk_size1 = (n-k-1+t-1)/t;
            thread_data[i].k = k;
            thread_data[i].U = U;
            thread_data[i].A = A;
            thread_data[i].L = L;
            thread_data[i].n = n;
            pthread_create(&threads[i],NULL,func2,(void*)&thread_data[i]);
        }

        for(int i=0;i<t;i++){
            pthread_join(threads[i], NULL); 
        }

        for(int i=0;i<t;i++){
            thread_data[i].thread_id = i;
            thread_data[i].chunk_size1 = (n-k-1+t-1)/t;
            thread_data[i].k = k;
            thread_data[i].U = U;
            thread_data[i].A = A;
            thread_data[i].L = L;
            thread_data[i].n = n;
            pthread_create(&threads[i],NULL,func3,(void*)&thread_data[i]);
        }

        for(int i=0;i<t;i++){
            pthread_join(threads[i], NULL); 
        }
    }

    auto end = std::chrono::steady_clock::now();

    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    std::cout << "Time taken: " << duration.count() << " milliseconds" << std::endl;

    output2dmatrix(L,n,"./data/L_pthread_"+to_string(n)+"_"+to_string(t)+".mat");
    output2dmatrix(U,n,"./data/U_pthread_"+to_string(n)+"_"+to_string(t)+".mat");
    output1dmatrix(pi,n,"./data/pi_pthread_"+to_string(n)+"_"+to_string(t)+".mat");

    clear2dmatrix(A,n);
    clear2dmatrix(L,n);
    clear2dmatrix(U,n);
    clear1dmatrix(pi);

    return 0;
}
