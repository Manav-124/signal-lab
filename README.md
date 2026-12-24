# Signal Lab

**Portable C11 digital signal processing for embedded sensor workflows.**

A small, host-testable C library for sample-by-sample filtering and signal analysis. Designed as an AI-assisted engineering portfolio prototype, separate from any employer or college source code.

```mermaid
flowchart LR
    A["Sensor samples"] --> B["Streaming FIR"]
    B --> C["RMS level"]
    B --> D["Goertzel bin magnitude"]
    C --> E["Diagnostics"]
    D --> E
```

## Run in under a minute

Requires a C11 compiler and Make (Linux/macOS or a similar toolchain).

```bash
make test
make demo
```

The demo generates synthetic sensor measurements at 1024 samples/s with strong 64 Hz and weaker 400 Hz components, then applies a three-tap smoothing filter and measures the remaining components. It does not use a real ADC.

## Design

| API | Purpose | Complexity |
| :--- | :--- | :--- |
| `sl_fir_init` | Copy filter coefficients into fixed storage | O(taps) |
| `sl_fir_push` | Update a circular buffer and filter one sample | O(taps) |
| `sl_rms` | Calculate window RMS with double-precision accumulation | O(n) |
| `sl_goertzel` | Evaluate one target frequency via a recurrence | O(n) |

No dynamic heap allocation. FIR capacity is 64 taps, using caller-owned state. All APIs return a success flag and reject invalid or nonfinite input. Use valid readable buffers of the specified lengths.

The Goertzel scale gives the amplitude of a bin-centred sinusoid (other signals and frequencies can experience spectral leakage). DC and Nyquist are deliberately excluded. A rectangular window is used; overlapping/windowed measurements are future work.

## Project layout

```text
include/signal_lab.h    Public embedded-friendly API
src/signal_lab.c       DSP implementation
examples/demo.c        Deterministic sensor-data experiment
tests/test_signal.c    Impulse, step, RMS, frequency + invalid-input tests
Makefile               Reproducible host build
```

## MCU integration notes

Use an ADC/DMA callback to fill a buffer, then process that buffer outside a time-critical interrupt. Verify timing, stack requirements, numeric precision and clock accuracy on the intended target. Host tests are not proof of performance on STM32 or other MCUs; no board-level integration or hardware benchmarking is claimed.
