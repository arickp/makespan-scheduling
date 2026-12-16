#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <algorithm>
#include <vector>
#include "util.h"
using namespace std;

Machine::Machine(size_t machine_num) : load(0), num(machine_num) { }

Machine::Machine(const Machine *other) {
    load = other->load;
    jobs = other->jobs;
}

Schedule::Schedule(const Schedule *other) {
    machines = other->machines;
}

/* Assigns a job to a machine */
void assign_job(int **p, Machine **machines, size_t job_num, size_t machine_num) {
    #ifdef DEBUG
    printf("Job %d will be run by machine %d (processing time: %d)\n",
        job_num, machine_num, p[job_num][machine_num]);
    #endif

    machines[machine_num]->jobs.push_back(job_num);
    machines[machine_num]->load += p[job_num][machine_num];
}

/* Returns a value indicating whether or not the first machine's load
 * is less than the second's machine load
 */
bool Machine::compare_load(const Machine lhs, const Machine rhs) {
    return lhs.load < rhs.load;
}

/* Gets the arithmetical mean of an array */
double get_average(long *a, size_t n) {
    size_t i;
    double sum = 0.0;

    for (i = 0; i < n; i++) {
        sum += a[i];
    }

    return sum / n;
}

/* Gets the makespan of a schedule */
int get_makespan(Machine **machines, size_t m) {
    size_t cur_machine;
    int makespan = 0;

    for (cur_machine = 0; cur_machine < m; cur_machine++) {
        if (machines[cur_machine]->jobs.size() && machines[cur_machine]->load > makespan) {
            makespan = machines[cur_machine]->load;
        }
    }

    return makespan;
}

/* Gets the makespan of a schedule */
int Schedule::get_makespan() {
    Machine *m = get_worst_machine();
    return m ? m->load : 0;
}

/* Returns the number of items in a vector of Booleans that are set to false */
size_t get_false_count(vector<bool> v) {
    size_t count = 0;

    for (vector<bool>::iterator it = v.begin(); it != v.end(); it++) {
        if (!*it) count++;
    }

    return count;
}

/* Creates an array of machines that is sorted in nondecreasing order
 * of their respective processing times for the specified job
 */
vector<Machine> get_sorted_machines(int **p, size_t job_num, size_t m) {
    vector<Machine> machines;
    machines.reserve(m);

    for (size_t cur_machine = 0; cur_machine < m; cur_machine++) {
        Machine m(cur_machine);
        m.load = p[job_num][cur_machine];
        machines.push_back(m);
    }

    sort(machines.begin(), machines.end(), Machine::compare_load);

    return machines;
}


/* Returns the difference in microseconds between the timevals lhs and rhs */
long get_usec_difference(struct timeval lhs, struct timeval rhs) {
    long total = 0;
    time_t lhs_sec = lhs.tv_sec;

    while (lhs_sec-- > rhs.tv_sec) total += 1000000;
    total += lhs.tv_usec - rhs.tv_usec;

    return total;
}

/* Gets the machine with the highest load */
Machine *Schedule::get_worst_machine() {
    int makespan = 0;
    Machine *m = NULL;

    for (vector<Machine>::iterator it = machines.begin(); it != machines.end(); it++) {
        if ((*it).jobs.size() && (*it).load > makespan) {
            makespan = (*it).load;
            m = &(*it);
        }
    }

    return m;
}
/* Safe malloc function */
void *xmalloc(size_t size) {
    void *p;

    p = malloc(size);
    if (!p) {
        fprintf(stderr, "Out of memory\n");
        exit(EXIT_FAILURE);
    }

    return p;
}
