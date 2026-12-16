#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <iostream>
#include <vector>
#include <assert.h>
#include "util.h"
using namespace std;

vector<bool> get_is_slow(int **p, size_t job_num, size_t n, size_t m) {
    vector<bool> is_slow(m);
    vector<Machine> sorted_machines = get_sorted_machines(p, job_num, m);

    for (size_t rank = 0; rank < sorted_machines.size(); rank++) {
        is_slow[sorted_machines[rank].num]
            = rank >= (job_num + 1) * ((float)m / n);
    }

    return is_slow;
}

void popelka(int **p, Machine **machines, size_t n, size_t m) {
    vector<Schedule> prev_set, this_set;

    // first set: job 1 on machine 1, job 1 on machine 2, job 1 on machine 3, ...
    vector<bool> is_slow = get_is_slow(p, 0, n, m);
    this_set.reserve(1);
    for (size_t cur_machine = 0; cur_machine < m; cur_machine++) {
        if (!is_slow[cur_machine]) {
            Schedule schedule;
            for (size_t cur_machine2 = 0; cur_machine2 < m; cur_machine2++) {
                Machine machine(cur_machine2);
                if (cur_machine == cur_machine2) {
                    machine.jobs.push_back(0);
                    machine.load += p[0][cur_machine];
                }
                schedule.machines.push_back(machine);
            }
            this_set.push_back(schedule);
        }
    }

    // subsequent sets: take the previous set and try all
    // permutations involving the next job
    for (size_t i = 1; i < n; i++) {
        vector<bool> is_slow = get_is_slow(p, i, n, m);

        #ifdef DEBUG
        cout << "POPELKA: computing for jobs 0 thru " << i;
        fflush(stdout);
        #endif

        prev_set = this_set;
        this_set.clear();
        this_set.reserve(prev_set.size() * get_false_count(is_slow));

        for (vector<Schedule>::iterator it = prev_set.begin();
             it != prev_set.end(); it++) {

            for (size_t cur_machine = 0; cur_machine < m; cur_machine++) {
                if (!is_slow[cur_machine]) {
                    #ifdef DEBUG
                    putchar('.');
                    fflush(stdout);
                    #endif

                    Schedule new_schedule(*it);
                    new_schedule.machines[cur_machine].jobs.push_back(i);
                    new_schedule.machines[cur_machine].load += p[i][cur_machine];
                    this_set.push_back(new_schedule);
                }
            }
        }

        if (i < n - 1) {
            prev_set = this_set;
        }

        #ifdef DEBUG
        cout << "done" << endl;
        fflush(stdout);
        #endif
    }

    #ifdef DEBUG
    cout << "POPELKA: " << this_set.size()
        << " permutations in final schedule set" << endl;
    #endif

    // now, look in the last set for the job with the best makespan
    int best_makespan = INT_MAX;
    Schedule *best_schedule = NULL;

    for (vector<Schedule>::iterator it = this_set.begin();
         it != this_set.end(); it++) {

        int makespan;

        if ((makespan = (*it).get_makespan()) < best_makespan) {
            best_makespan = makespan;
            best_schedule = &(*it);
        }
    }
    assert(best_schedule);

    // found the best schedule, so assign each job now
    for (size_t cur_machine = 0; cur_machine < m; cur_machine++) {
        Machine machine = best_schedule->machines[cur_machine];
        for (vector<size_t>::iterator cur_job_it = machine.jobs.begin();
             cur_job_it != machine.jobs.end(); cur_job_it++) {

            assign_job(p, machines, *cur_job_it, cur_machine);
        }
    }
}
