#include<iostream>
#include<omp.h>
int steps=10000000;
double sum_pi=0;
int main(){
    double step_size = 1.0 / steps;
    double start_time=omp_get_wtime();
    #pragma omp parallel for num_threads(6) reduction(+:sum_pi)
    for(int i=0;i<steps;i++){
        double x = (i + 0.5) * step_size;
        sum_pi += 4.0 / (1.0 + x*x)* step_size;
    }
    double end_time=omp_get_wtime();
    std::cout<<sum_pi<<std::endl<<end_time-start_time<<std::endl;
}