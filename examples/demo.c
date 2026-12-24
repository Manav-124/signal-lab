#include "signal_lab.h"
#include <math.h>
#include <stdio.h>

#define N 256
#define PI 3.14159265358979323846
#define FS 1024.0f

int main(void)
{
    float samples[N], filtered[N], rms, peak, rejected;
    const float taps[] = {0.25f, 0.5f, 0.25f};
    sl_fir fir;
    if (!sl_fir_init(&fir, taps, 3)) return 1;
    for (size_t i = 0; i < N; ++i) {
        /* Synthetic sensor data, not a physical ADC capture. */
        double t = (double)i / FS;
        samples[i] = (float)(sin(2 * PI * 64 * t) + 0.2 * sin(2 * PI * 400 * t));
        if (!sl_fir_push(&fir, samples[i], &filtered[i])) return 1;
    }
    if (!sl_rms(filtered, N, &rms) ||
        !sl_goertzel(filtered, N, FS, 64, &peak) ||
        !sl_goertzel(filtered, N, FS, 400, &rejected)) return 1;
    printf("Synthetic sensor samples: %d at %.0f samples/s\n", N, (double)FS);
    printf("Filtered RMS: %.4f\n", (double)rms);
    printf("64 Hz magnitude: %.4f\n400 Hz magnitude: %.4f\n",
           (double)peak, (double)rejected);
    return 0;
}
