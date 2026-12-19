/* Numerically stable, population-variance vibration estimator; no SDK access. */
#include "motion_metrics.h"
#include <math.h>
#include <stddef.h>
#include <string.h>

void motion_window_reset(motion_window_t *window)
{
    if (window != NULL)
    {
        memset(window, 0, sizeof(*window));
    }
}

bool motion_window_add(motion_window_t *window, const float acceleration_g[3],
    uint32_t samples, float *rms_g)
{
    if (window == NULL || acceleration_g == NULL || rms_g == NULL || samples < 2U)
    {
        return false;
    }
    for (uint32_t axis = 0U; axis < 3U; ++axis)
    {
        if (!isfinite(acceleration_g[axis]) || fabsf(acceleration_g[axis]) > 8.0F)
        {
            motion_window_reset(window);
            return false;
        }
    }
    if (window->count >= samples)
    {
        motion_window_reset(window);
    }
    window->count++;
    for (uint32_t axis = 0U; axis < 3U; ++axis)
    {
        const float delta = acceleration_g[axis] - window->mean[axis];
        window->mean[axis] += delta / (float)window->count;
        window->sum_squared_delta[axis] += delta * (acceleration_g[axis] - window->mean[axis]);
    }
    if (window->count != samples)
    {
        return false;
    }
    float power_g2 = 0.0F;
    for (uint32_t axis = 0U; axis < 3U; ++axis)
    {
        power_g2 += window->sum_squared_delta[axis] / (float)samples;
    }
    *rms_g = sqrtf(fmaxf(0.0F, power_g2));
    motion_window_reset(window);
    return true;
}
