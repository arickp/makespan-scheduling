#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>
#include "util.h"
void opt(int **,Machine **,size_t,size_t);
void popelka(int **,Machine **,size_t,size_t);
void ibarra_kim_1(int **,Machine **,size_t,size_t);
void ibarra_kim_2(int **,Machine **,size_t,size_t);
int brute(const std::vector<std::vector<int>>& p, size_t job, std::vector<int>& loads) {
    if(job==p.size()) return *std::max_element(loads.begin(),loads.end());
    int best=1000000;
    for(size_t m=0;m<loads.size();++m){
        loads[m]+=p[job][m];best=std::min(best,brute(p,job+1,loads));loads[m]-=p[job][m];
    }
    return best;
}
int main(){
    std::mt19937 rng(42);int checks=0;
    for(size_t n=1;n<=5;++n)for(size_t m=1;m<=3;++m)for(int trial=0;trial<4;++trial){
        std::vector<std::vector<int>> matrix(n,std::vector<int>(m));
        std::vector<int*> rows;
        for(auto &row:matrix){for(auto &x:row)x=1+rng()%20;rows.push_back(row.data());}
        std::vector<int> loads(m);int expected=brute(matrix,0,loads);
        typedef void (*Algorithm)(int**,Machine**,size_t,size_t);
        Algorithm algorithms[]={opt,ibarra_kim_1,ibarra_kim_2,popelka};
        for(int a=0;a<4;++a){
            std::vector<Machine*> machines;for(size_t j=0;j<m;++j)machines.push_back(new Machine(j));
            algorithms[a](rows.data(),machines.data(),n,m);
            std::vector<int> counts(n);int makespan=0;
            for(size_t j=0;j<m;++j){int sum=0;for(auto job:machines[j]->jobs){assert(job<n);++counts[job];sum+=matrix[job][j];}
                assert(sum==machines[j]->load);makespan=std::max(makespan,sum);delete machines[j];}
            for(auto count:counts)assert(count==1);
            assert(makespan>=expected);if(a==0)assert(makespan==expected);++checks;
        }
    }
    std::cout<<"PASS "<<checks<<" schedules: complete assignments, consistent loads, exact solver vs independent oracle\n";
}
