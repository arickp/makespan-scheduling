#ifndef _UTIL_H
#define _UTIL_H
using namespace std;
#include <time.h>
#include <vector>

class Machine {
    public:
        Machine(size_t);
        Machine(const Machine *);
        vector<size_t> jobs;
        int load;
        size_t num;
        static bool compare_load(Machine, Machine);
};

class Schedule {
    public:
        Schedule() {};
        Schedule(const Schedule *);
        vector<Machine> machines;
        int get_makespan();
        Machine *get_worst_machine();
};

void assign_job(int **, Machine **, size_t, size_t);
int get_makespan(Machine **, size_t);
double get_average(long *, size_t);
size_t get_false_count(vector<bool>);
vector<Machine> get_sorted_machines(int **, size_t, size_t);
long get_usec_difference(struct timeval, struct timeval);
void *xmalloc(size_t);

#endif
