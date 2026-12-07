/* Copyright (c) 2026 SIGCLEAR PTE. LTD. */
#include <math.h>
#include <stddef.h>

#define DEMOQC_OK 0
#define DEMOQC_INVALID 1
#define DEMOQC_NONFINITE 2
/*^*/

int demoqc_smooth(const double *input, long n, long window, double *output)
/*< Centered moving mean with truncated edge windows. Positive odd window <= n; finite inputs; nonoverlapping buffers of n doubles. Return DEMOQC_OK, DEMOQC_INVALID or DEMOQC_NONFINITE. >*/
{
    long i, j, half, first, last;
    double scale;
    long double mean;

    if (input == NULL || output == NULL || input == output || n < 1 ||
        window < 1 || window > n || window % 2 == 0)
        return DEMOQC_INVALID;
    for (i = 0; i < n; ++i)
        if (!isfinite(input[i])) return DEMOQC_NONFINITE;

    half = window / 2;
    for (i = 0; i < n; ++i) {
        first = i < half ? 0 : i - half;
        last = half > n - 1 - i ? n - 1 : i + half;
        scale = 0.0;
        for (j = first; j <= last; ++j)
            if (fabs(input[j]) > scale) scale = fabs(input[j]);
        mean = 0.0L;
        if (scale != 0.0) {
            for (j = first; j <= last; ++j)
                mean += (long double)input[j] / (long double)scale;
            mean /= (long double)(last - first + 1);
            /* Bound tiny rounding excursions before restoring the scale. */
            if (mean > 1.0L) mean = 1.0L;
            if (mean < -1.0L) mean = -1.0L;
        }
        output[i] = (double)(mean * (long double)scale);
    }
    return DEMOQC_OK;
}

int demoqc_rms(const double *input, long n, double *result)
/*< Root mean square of n finite samples. Scale the sum of squares to avoid intermediate overflow. Return DEMOQC_OK, DEMOQC_INVALID or DEMOQC_NONFINITE; write result only on success. >*/
{
    long i;
    double scale = 0.0, sum = 1.0, value, ratio;

    if (input == NULL || result == NULL || n < 1) return DEMOQC_INVALID;
    for (i = 0; i < n; ++i) {
        if (!isfinite(input[i])) return DEMOQC_NONFINITE;
        value = fabs(input[i]);
        if (value == 0.0) continue;
        if (scale < value) {
            ratio = scale / value;
            sum = 1.0 + sum * ratio * ratio;
            scale = value;
        } else {
            ratio = value / scale;
            sum += ratio * ratio;
        }
    }
    *result = scale == 0.0 ? 0.0 : scale * sqrt(sum / (double)n);
    return DEMOQC_OK;
}
