#include "../../include/io/profiler.h"

#ifndef TESTES

/* Keep ISO C happy when profiling is disabled */
int __profiler_disabled;

#else

#include <stdio.h>
#include <string.h>

/* We will support Q1..Q9 */
static double totals[10] = {0};

static int label_to_index(const char *label)
{
    if (label[0] == 'Q' && label[1] >= '0' && label[1] <= '9')
        return label[1] - '0';
    return 0;
}

void profiler_stop(const char *label, profiler_t *p)
{
    struct timespec end;
    clock_gettime(CLOCK_MONOTONIC, &end);

    double elapsed =
        (end.tv_sec - p->start.tv_sec) +
        (double)(end.tv_nsec - p->start.tv_nsec) / 1e9;

    int idx = label_to_index(label);
    if (idx > 0)
        totals[idx] += elapsed;
}

void profiler_print_totals(void)
{
    printf("\n===== QUERY PROFILING =====\n");

    for (int i = 1; i <= 9; i++) {
        if (totals[i] > 0.0)
            printf("Q%d total: %.6f sec\n", i, totals[i]);
    }

    printf("===========================\n");
}

static struct timespec total_start;

void profiler_total_start(void)
{
    clock_gettime(CLOCK_MONOTONIC, &total_start);
}

void profiler_total_end(void)
{
    struct timespec end;
    clock_gettime(CLOCK_MONOTONIC, &end);

    double elapsed =
        (end.tv_sec - total_start.tv_sec) +
        (double)(end.tv_nsec - total_start.tv_nsec) / 1e9;

    printf("\nTOTAL EXECUTION TIME: %.6f sec\n", elapsed);
}

#endif
