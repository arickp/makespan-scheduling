#include <stdlib.h>
#include <limits.h>
#include "util.h"

void ibarra_kim_1(int **p, Machine **machines, size_t n, size_t m) {
    long long int this_load, best_load;
    size_t cur_job, cur_machine, best_machine;

    /* Iterate for each job */
    for (cur_job = 0; cur_job < n; cur_job++) {
        /* Find the machine that can run this machine while increasing
         * its load the least
         */
        best_load = LLONG_MAX;
        best_machine = 0;

        for (cur_machine = 0; cur_machine < m; cur_machine++) {
            this_load = (long long)machines[cur_machine]->load
                + p[cur_job][cur_machine];

            if (this_load < best_load) {
                best_load = this_load;
                best_machine = cur_machine;
            }
        }

        assign_job(p, machines, cur_job, best_machine);
    }
}
