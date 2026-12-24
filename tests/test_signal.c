#include "signal_lab.h"
#include <assert.h>
#include <math.h>
#include <float.h>
#include <stdio.h>

#define PI 3.14159265358979323846
#define NEAR(a,b,t) assert(fabs((double)(a)-(double)(b)) < (t))

static void test_fir(void)
{
    sl_fir f;
    float out;
    float taps[] = {0.25f, 0.5f, 0.25f};
    assert(sl_fir_init(&f, taps, 3));
    const float expected[] = {0.25f, 0.5f, 0.25f, 0, 0};
    for (size_t i = 0; i < 5; ++i) {
        assert(sl_fir_push(&f, i == 0 ? 1.0f : 0, &out));
        NEAR(out, expected[i], 1e-6);
    }
    for (size_t i = 0; i < 6; ++i) assert(sl_fir_push(&f, 2, &out));
    NEAR(out, 2, 1e-6);
    size_t cursor = f.cursor;
    assert(!sl_fir_push(&f, NAN, &out));
    assert(f.cursor == cursor);
    assert(!sl_fir_init(&f, taps, 0));
    assert(!sl_fir_init(&f, taps, SL_MAX_TAPS + 1));
    assert(!sl_fir_init(NULL, taps, 3));
    const float large[] = {2.0f};
    assert(sl_fir_init(&f, large, 1));
    assert(!sl_fir_push(&f, FLT_MAX, &out));
    assert(f.cursor == 0);
}

static void test_rms(void)
{
    float samples[] = {-3, 3, -3, 3}, out;
    assert(sl_rms(samples, 4, &out));
    NEAR(out, 3, 1e-6);
    assert(!sl_rms(samples, 0, &out));
    assert(!sl_rms(NULL, 4, &out));
    samples[0] = INFINITY;
    assert(!sl_rms(samples, 4, &out));
    const float extremes[] = {FLT_MAX, -FLT_MAX};
    assert(sl_rms(extremes, 2, &out));
    assert(out == FLT_MAX);
}

static void test_goertzel(void)
{
    float samples[128], match, other;
    for (size_t i = 0; i < 128; ++i)
        samples[i] = (float)(0.7 * sin(2 * PI * 8 * i / 128));
    assert(sl_goertzel(samples, 128, 1280, 80, &match));
    assert(sl_goertzel(samples, 128, 1280, 160, &other));
    NEAR(match, 0.7, 1e-5);
    NEAR(other, 0, 1e-5);
    assert(!sl_goertzel(samples, 128, 1280, 640, &other));
    assert(!sl_goertzel(samples, 128, 1280, 0, &other));
    assert(!sl_goertzel(samples, 1, 1280, 80, &other));
    samples[5] = NAN;
    assert(!sl_goertzel(samples, 128, 1280, 80, &other));
}

int main(void)
{
    test_fir();
    test_rms();
    test_goertzel();
    puts("PASS: FIR impulse/step response, RMS, frequency detection and invalid input");
    return 0;
}
