#include <bits/stdc++.h>
#include <random>
#include <omp.h>
#include <chrono>
using namespace std;

#define SEED 123456L

int main(int argc, char *argv[]) {
    int n = std::stoi(argv[1]);
    //int t = std::stoi(argv[2]);
    auto start = std::chrono::steady_clock::now();
    std::mt19937_64 rng(SEED);
    string filename = "./data/A_"+to_string(n)+".mat";
    std::ofstream output(filename);

    // for(int k=0;k<n/t;k++){
    //     #pragma omp parallel num_threads(t)
    //     {
    //         int thread_num = omp_get_thread_num();
    //         rng.seed(SEED + thread_num);
    //         std::uniform_real_distribution<double> dist(0.0, 1.0);
    //         std::ostringstream thread_output;

    //         for (int j = 0; j < n; ++j) {
    //             double rand_num = dist(rng);
    //             thread_output << rand_num << " ";
    //         }
    //         #pragma omp critical
    //         {
    //             output << thread_output.str() << std::endl;
    //         }
    //     }
    // }

    // #pragma omp barrier

    // #pragma omp parallel num_threads(n%t)
    // {
    //     int thread_num = omp_get_thread_num();
    //     rng.seed(SEED + thread_num);
    //     std::uniform_real_distribution<double> dist(0.0, 1.0);
    //     std::ostringstream thread_output;

    //     for (int j = 0; j < n; ++j) {
    //         double rand_num = dist(rng);
    //         thread_output << rand_num << " ";
    //     }
    //     #pragma omp critical
    //     {
    //         output << thread_output.str() << std::endl;
    //     }
    // }
    // output.close();

    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            std::uniform_real_distribution<double> dist(0.0, 1.0);
            double rand_num = abs(drand48());
            output<<rand_num<<" ";
        }
        output<<"\n";
    }
    output.close();

    auto end = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    std::cout << "Time taken: " << duration.count() << " milliseconds" << std::endl;

    int check_val = n * n;
    std::ifstream input(filename);
    int count_val = 0;
    double val;
    while (input >> val) {
        ++count_val;
    }
    input.close();
    std::cout << "Total elements written: " << count_val << ", Expected: " << check_val << std::endl;

    return 0;
}
