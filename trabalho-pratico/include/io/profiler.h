#ifndef PROFILER_H
#define PROFILER_H

#ifdef TESTES

#include <time.h>

/**
 * @brief Profiler timer instance.
 *
 * This structure stores the start time of a profiling interval.
 * It is opaque to users and should only be manipulated through
 * the PROFILE_START and PROFILE_END macros.
 */
typedef struct {
    struct timespec start;
} profiler_t;

/**
 * @brief Start profiling a named code block.
 *
 * This macro declares a local profiler timer and stores the current time.
 * The same name must be passed later to PROFILE_END().
 *
 * @param name Logical name of the profiled block (e.g. Q1, Q2, LOADER).
 */
#define PROFILE_START(name) \
    profiler_t __profiler_##name; \
    clock_gettime(CLOCK_MONOTONIC, &__profiler_##name.start);

/**
* @brief Stop profiling a named code block.
*
* Computes the elapsed time since the corresponding PROFILE_START()
* and accumulates it in the profiler totals.
*
* @param name Logical name of the profiled block.
*/
#define PROFILE_END(name) \
    profiler_stop(#name, &__profiler_##name);

/**
* @ingroup profiler
* @brief Stop a profiler timer and accumulate its elapsed time.
*
* This function is normally called through the PROFILE_END() macro.
*
* @param label Logical name of the timed section (e.g. "Q1", "LOADER").
* @param p     Profiler timer instance created by PROFILE_START().
*/
void profiler_stop(const char *label, profiler_t *p);
/**
 * @ingroup profiler
 * @brief Print the accumulated execution time of all profiled blocks.
 *
 * Typically prints the total time for each query (Q1, Q2, …) and the loader.
 */
void profiler_print_totals(void);

/**
 * @ingroup profiler
 * @brief Start measuring total program execution time.
 *
 * Should be called once at the beginning of the TESTES main().
 */
void profiler_total_start(void);

/**
 * @ingroup profiler
 * @brief Stop measuring total program execution time and print it.
 *
 * Should be called once at the end of the TESTES main().
 */
void profiler_total_end(void);

#else

/**
 * @brief In principal builds all profiling macros disappear.
 *
 * These definitions ensure that profiling introduces zero overhead
 * and no additional code when TESTES is not defined.
 */
#define PROFILE_START(name)
#define PROFILE_END(name)

#endif

#endif
