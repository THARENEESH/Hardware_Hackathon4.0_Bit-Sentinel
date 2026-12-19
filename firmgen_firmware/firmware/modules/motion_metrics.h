/* Portable motion statistics. Caller exclusively owns each state object. */
#ifndef MOTION_METRICS_H
#define MOTION_METRICS_H
#include <stdbool.h>
#include <stdint.h>

typedef struct
{
    uint32_t count;
    float mean[3];
    float sum_squared_delta[3];
} motion_window_t;

/** @brief Clears an acceleration window without allocating memory.
 * @param[out] window Exclusive caller storage; NULL is ignored. Nonblocking.
 */
void motion_window_reset(motion_window_t *window);

/** @brief Adds one acceleration vector and returns population AC RMS when full.
 * @param[in,out] window Exclusive running state; reset before first use.
 * @param[in] acceleration_g Borrowed three-axis finite acceleration in g.
 * @param[in] samples Window size, at least two samples.
 * @param[out] rms_g Updated only upon completion, in g RMS.
 * @return True when a complete window was returned; false for warming or invalid
 * input. Invalid vectors reset the window. Completed windows reset automatically.
 * @note Nonblocking; no pointers are retained.
 */
bool motion_window_add(motion_window_t *window, const float acceleration_g[3],
    uint32_t samples, float *rms_g);
#endif
