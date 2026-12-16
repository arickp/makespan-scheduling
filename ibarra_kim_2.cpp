#include <stdlib.h>
#include <limits.h>
#include "util.h"

/* Initializes the array that keeps track of which jobs
 * have been scheduled so far
 */
bool *init_is_scheduled(int **, size_t n) {
    bool *is_scheduled;
    size_t i;

    is_scheduled = (bool *)xmalloc(sizeof(bool) * n);
    for (i = 0; i < n; i++) {
        is_scheduled[i] = false;
    }

    return is_scheduled;
}

/* Returns the index of the next unscheduled job, or -1 if no such job exists */
int get_next_unscheduled(bool *is_scheduled, size_t n) {
    size_t i;

    for (i = 0; i < n; i++) {
        if (!is_scheduled[i]) {
            return i;
        }
    }

    return -1;
}

void ibarra_kim_2(int **p, Machine **machines, size_t n, size_t m) {
    long long int this_load, best, best_this_job;
    size_t cur_job, cur_machine, best_job, best_machine, best_machine_this_job;

    /* In this algorithm, we need to keep track of which jobs
     * have been scheduled so far
     */
    bool *is_scheduled = init_is_scheduled(p, n);

    /* Loop until all jobs have been scheduled */
    while (get_next_unscheduled(is_scheduled, n) != -1) {
        best = LLONG_MAX;
        best_job = 0;
        best_machine = 0;

        /* Loop through the jobs */
        for (cur_job = 0; cur_job < n; cur_job++) {
            /* Only look at unscheduled jobs */
            if (!is_scheduled[cur_job]) {
                /* Which machine can do this job while increasing its
                 * load the least? */
                best_this_job = LLONG_MAX;
                best_machine_this_job = 0;

                for (cur_machine = 0; cur_machine < m; cur_machine++) {
                    this_load = (long long)machines[cur_machine]->load
                        + p[cur_job][cur_machine];

                    if (this_load < best_this_job) {
                        best_this_job = this_load;
                        best_machine_this_job = cur_machine;
                    }
                }

                /* Is this the best job to run so far? */
                if (best_this_job < best) {
                    best = best_this_job;
                    best_job = cur_job;
                    best_machine = best_machine_this_job;
                }
            }
        }

        assign_job(p, machines, best_job, best_machine);
        is_scheduled[best_job] = true;
    }

    free(is_scheduled);
}
