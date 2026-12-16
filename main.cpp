#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <ctype.h>
#include <limits.h>
#include <time.h>
#include <unistd.h>
#include <sys/time.h>
#include "util.h"
#include "main.h"

int main(int argc, char *argv[]) {
    int **p;
    size_t n, m;
    int makespans[NUM_ALGS][NUM_TRIALS];
    long runtimes[NUM_ALGS][NUM_TRIALS];
    bool random, run_opt;

    if (argc == 2 && (!strcmp(argv[1], "-h") || !strcmp(argv[1], "--help"))) {
        printf("Usage: %s num_jobs num_machines random?(y/n) [run_opt?(y/n)] [seed]\n", argv[0]);
        return EXIT_SUCCESS;
    }
    if (argc < 4 || argc > 6) {
        fprintf(stderr, "usage: %s num_jobs num_machines "
            "random?(y/n) [run_opt?(y/n)] [seed]\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *end;
    long jobs = strtol(argv[1], &end, 10);
    if (!*argv[1] || *end || jobs <= 0 || jobs > INT_MAX / 100) {
        fputs("num_jobs must be a positive bounded integer\n", stderr); return EXIT_FAILURE;
    }
    long machine_count = strtol(argv[2], &end, 10);
    if (!*argv[2] || *end || machine_count <= 0 || machine_count > INT_MAX / 100) {
        fputs("num_machines must be a positive bounded integer\n", stderr); return EXIT_FAILURE;
    }
    n = (size_t)jobs; m = (size_t)machine_count;
    if ((strcmp(argv[3], "y") && strcmp(argv[3], "n")) ||
        (argc > 4 && strcmp(argv[4], "y") && strcmp(argv[4], "n"))) {
        fputs("Flags must be y or n\n", stderr); return EXIT_FAILURE;
    }

    // arg 3 - random processing times?
    random = toupper(argv[3][0]) == 'Y';

    // arg 4 - run OPT?
    if (argc > 4) {
        run_opt = toupper(argv[4][0]) == 'Y';
    } else {
        run_opt = RUN_OPT_DEFAULT;
    }

    unsigned int seed = (unsigned int)time(NULL);
    if (argc > 5) {
        unsigned long parsed = strtoul(argv[5], &end, 10);
        if (!*argv[5] || argv[5][0] == '-' || *end || parsed > UINT_MAX) {
            fputs("seed must be an unsigned integer\n", stderr); return EXIT_FAILURE;
        }
        seed = (unsigned int)parsed;
    }
    srand(seed);
    printf("Seed: %u\n", seed);

    // run each algorithm repeatedly
    for (unsigned int t = 0; t < NUM_TRIALS; t++) {
        p = init_jobs(n, m, random);
        if (run_opt) run_algorithm(opt, OPT, p, makespans, runtimes, n, m, t);
        run_algorithm(popelka, POPELKA, p, makespans, runtimes, n, m, t);
        run_algorithm(ibarra_kim_1, IBARRA_KIM_1, p, makespans, runtimes, n, m, t);
        run_algorithm(ibarra_kim_2, IBARRA_KIM_2, p, makespans, runtimes, n, m, t);
        destroy_jobs(p, n);
    }

    // show results
    if (run_opt) show_results(OPT, makespans, runtimes, run_opt);
    show_results(POPELKA, makespans, runtimes, run_opt);
    show_results(IBARRA_KIM_1, makespans, runtimes, run_opt);
    show_results(IBARRA_KIM_2, makespans, runtimes, run_opt);

    return EXIT_SUCCESS;
}

int** init_jobs(size_t n, size_t m, bool random) {
    int **p;
    size_t cur_machine, cur_job;


    p = (int **)xmalloc(sizeof(int *) * n);
    for (cur_job = 0; cur_job < n; cur_job++) {
        p[cur_job] = (int *)xmalloc(sizeof(int) * m);
    }


    for (cur_job = 0; cur_job < n; cur_job++) {
        for (cur_machine = 0; cur_machine < m; cur_machine++) {
            if (random) {
                p[cur_job][cur_machine] = (rand() % 100) + 1;
            } else {
                p[cur_job][cur_machine] = m - cur_job > cur_machine ? 1 : 999999;
            }
        }
    }

    #ifdef DEBUG
    puts("jobs by machine:");
    for (cur_job = 0; cur_job < n; cur_job++) {
        for (cur_machine = 0; cur_machine < m; cur_machine++) {
            printf("%3d%c", p[cur_job][cur_machine], cur_machine < m - 1 ? ' ' : '\n');
        }
    }
    #endif

    return p;
}

Machine **init_machines(size_t m) {
    Machine **machines;
    size_t cur_machine;

    machines = (Machine **)malloc(sizeof(Machine *) * m);
    for (cur_machine = 0; cur_machine < m; cur_machine++) {
        machines[cur_machine] = new Machine(cur_machine);
    }

    return machines;
}

char *get_algorithm_name(int alg_type) {
    char *alg_name;

    alg_name = (char *)xmalloc(sizeof(char) * 20);

    switch (alg_type) {
        case IBARRA_KIM_1:
            strcpy(alg_name, "IBARRA-KIM-1");
            break;

        case IBARRA_KIM_2:
            strcpy(alg_name, "IBARRA-KIM-2");
            break;

        case OPT:
            strcpy(alg_name, "OPT");
            break;

        case POPELKA:
            strcpy(alg_name, "POPELKA");
            break;

        default:
            bzero(alg_name, 20);
    }

    return alg_name;
}

void run_algorithm(void (*alg)(int **, Machine **, size_t, size_t),
    int alg_type, int **p, int makespans[][NUM_TRIALS], long runtimes[][NUM_TRIALS],
    size_t n, size_t m, unsigned int trial_num) {

    Machine **machines;
    struct timeval start, end;
    char *alg_name = get_algorithm_name(alg_type);

    machines = init_machines(m);
    gettimeofday(&start, NULL);
    alg(p, machines, n, m);
    gettimeofday(&end, NULL);
    makespans[alg_type][trial_num] = get_makespan(machines, m);
    #ifdef DEBUG
    printf("%s makespan: %d\n", alg_name, makespans[alg_type][trial_num]);
    #endif
    runtimes[alg_type][trial_num] = get_usec_difference(end, start);
    destroy_machines(machines, m);
    usleep(1000);

    free(alg_name);
}

void destroy_machines(Machine **machines, size_t m) {
    size_t cur_machine;

    for (cur_machine = 0; cur_machine < m; cur_machine++) {
        delete machines[cur_machine];
    }

    free(machines);
}

void destroy_jobs(int **p, size_t n) {
    size_t cur_job;

    if (p) {
        for (cur_job = 0; cur_job < n; cur_job++) {
            free(p[cur_job]);
        }
        free(p);
    }
}

void show_results(int alg_type, int makespans[][NUM_TRIALS],
    long runtimes[][NUM_TRIALS], bool ran_opt) {

    unsigned int trial;
    char *alg_name = get_algorithm_name(alg_type);
    float c, c_sum;
    double mean_makespan = 0;
    for (trial = 0; trial < NUM_TRIALS; ++trial) mean_makespan += makespans[alg_type][trial];
    printf("%s avg makespan: %.2f\n", alg_name, mean_makespan / NUM_TRIALS);

    #ifdef DEBUG
    printf("%s running times (ms): ", alg_name);
    for (trial = 0; trial < NUM_TRIALS; trial++) {
        printf("%f%c", runtimes[alg_type][trial] / 1000.0,
            trial < NUM_TRIALS - 1 ? ' ' : '\n');
    }
    #endif
    printf("%s avg running time (ms): %lf\n", alg_name,
        get_average(runtimes[alg_type], NUM_TRIALS) / 1000.0);

    if (ran_opt && alg_type != OPT) {
        c_sum = 0.0;
        #ifdef DEBUG
        printf("%s competitive ratios: ", alg_name);
        #endif
        for (trial = 0; trial < NUM_TRIALS; trial++) {
            c = (float)makespans[alg_type][trial] / (float)makespans[OPT][trial];
            c_sum += c;
            #ifdef DEBUG
            printf("%.2f%c", c, trial < NUM_TRIALS - 1 ? ' ' : '\n');
            #endif
        }
        printf("%s avg competitive ratio: %lf\n", alg_name, c_sum / NUM_TRIALS);
    }

    free(alg_name);
}
