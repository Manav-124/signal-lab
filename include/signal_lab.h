#ifndef SIGNAL_LAB_H
#define SIGNAL_LAB_H

#include <stdbool.h>
#include <stddef.h>

#define SL_MAX_TAPS 64u

typedef struct {
    float taps[SL_MAX_TAPS];
    float history[SL_MAX_TAPS];
    size_t length;
    size_t cursor;
} sl_fir;

/* Initialize from newest-to-oldest coefficients. Zero initial history. */
bool sl_fir_init(sl_fir *filter, const float *taps, size_t length);
/* Process one sample. Returns false for invalid state or nonfinite input/output. */
bool sl_fir_push(sl_fir *filter, float sample, float *output);
/* Computes root mean square including DC; false on empty or invalid input. */
bool sl_rms(const float *samples, size_t n, float *output);
/* Normalized frequency-bin magnitude. Frequency must be strictly below Nyquist
   and greater than zero. Exact sinusoidal amplitude for bin-centred signals. */
bool sl_goertzel(const float *samples, size_t n, float fs_hz, float frequency_hz,
                 float *output);

#endif
