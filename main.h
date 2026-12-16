#ifndef _MAIN_H
#define _MAIN_H
#include "util.h"
#define RUN_OPT_DEFAULT   true

#define NUM_ALGS    4
enum algs {
    IBARRA_KIM_1,
    IBARRA_KIM_2,
    OPT,
    POPELKA
};

int **init_jobs(size_t, size_t, bool);
Machine **init_machines(size_t);
char *get_algorithm_name(int);
void run_algorithm(void (int **, Machine **, size_t, size_t),
    int, int **, int [][NUM_TRIALS], long [][NUM_TRIALS],
    size_t, size_t, unsigned int);
void destroy_jobs(int **, size_t);
void destroy_machines(Machine **, size_t);
void show_results(int, int [][NUM_TRIALS], long [][NUM_TRIALS], bool);

extern void ibarra_kim_1(int **, Machine **, size_t, size_t);
extern void ibarra_kim_2(int **, Machine **, size_t, size_t);
extern void opt(int **, Machine **, size_t, size_t);
extern void popelka(int **, Machine **, size_t, size_t);
#endif
