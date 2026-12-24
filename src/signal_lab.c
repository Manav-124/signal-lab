#include "signal_lab.h"
#include <float.h>
#include <math.h>

#define SL_PI 3.14159265358979323846264338327950288

bool sl_fir_init(sl_fir *filter, const float *taps, size_t length)
{
    if (!filter || !taps || length == 0 || length > SL_MAX_TAPS) return false;
    sl_fir next = {0};
    for (size_t i = 0; i < length; ++i) {
        if (!isfinite(taps[i])) return false;
        next.taps[i] = taps[i];
    }
    next.length = length;
    *filter = next;
    return true;
}

bool sl_fir_push(sl_fir *filter, float sample, float *output)
{
    if (!filter || !output || !isfinite(sample) || filter->length == 0 ||
        filter->length > SL_MAX_TAPS || filter->cursor >= filter->length)
        return false;

    double acc = (double) sample * filter->taps[0];
    size_t index = filter->cursor;
    for (size_t i = 1; i < filter->length; ++i) {
        index = index ? index - 1 : filter->length - 1;
        acc += (double)filter->taps[i] * filter->history[index];
    }
    if (!isfinite(acc) || fabs(acc) > FLT_MAX) return false;
    filter->history[filter->cursor] = sample;
    filter->cursor = (filter->cursor + 1) % filter->length;
    *output = (float)acc;
    return true;
}

bool sl_rms(const float *samples, size_t n, float *output)
{
    if (!samples || !output || n == 0) return false;
    double average = 0.0;
    for (size_t i = 0; i < n; ++i) {
        if (!isfinite(samples[i])) return false;
        double squared = (double)samples[i] * samples[i];
        average += (squared - average) / (double)(i + 1);
    }
    double result = sqrt(average);
    if (!isfinite(result) || result > FLT_MAX) return false;
    *output = (float)result;
    return true;
}

bool sl_goertzel(const float *samples, size_t n, float fs_hz, float frequency_hz,
                 float *output)
{
    if (!samples || !output || n < 2 || !isfinite(fs_hz) ||
        !isfinite(frequency_hz) || fs_hz <= 0 || frequency_hz <= 0 ||
        frequency_hz >= fs_hz / 2.0f) return false;

    double w = 2.0 * SL_PI * (double)frequency_hz / fs_hz;
    double cosine = cos(w), sine = sin(w);
    double previous = 0, before = 0;
    for (size_t i = 0; i < n; ++i) {
        if (!isfinite(samples[i])) return false;
        double current = samples[i] + 2 * cosine * previous - before;
        before = previous;
        previous = current;
    }
    double magnitude = 2.0 * hypot(previous - cosine * before, sine * before) / (double)n;
    if (!isfinite(magnitude) || magnitude > FLT_MAX) return false;
    *output = (float)magnitude;
    return true;
}
