/* Piecewise-linear interpolation in a strictly increasing table (example library).
   The build generates interp.h from the marked blocks below and merges it into exlib.h:
   a block that follows a blank line and ends in a caret comment is copied as is;
   a function header followed by a doc comment in angle brackets becomes a prototype. */

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <license.h>

#define EXLIB_CLAMP  0  /* outside the table: the end value */
#define EXLIB_NAN    1  /* outside the table: NaN */
#define EXLIB_EXTRAP 2  /* outside the table: extend the end segment */
/*^*/

int exlib_increasing(const double *x, long n)
/*< Unprotected table check: 1 if n >= 2 and x[0] < x[1] < ... < x[n-1], else 0. No myorg.mypkg entitlement is required. >*/
{
    long i;

    if (x == NULL || n < 2) return 0;
    for (i = 1; i < n; i++)
        if (!(x[i] > x[i-1])) return 0;
    return 1;
}

double exlib_interp1(const double *x, const double *y, long n, double xq, int outside)
/*< Interpolate the table (x,y) at xq. Requires myorg.mypkg / interpolation; a denied license terminates the caller. x strictly increasing, n at least 2; outside: EXLIB_CLAMP, EXLIB_NAN or EXLIB_EXTRAP. >*/
{
    long lo, hi, mid;

    /* Check at the operation boundary, including direct C/FFI callers.
       A missing product terminates in sg_license_check; a missing feature
       returns zero, which must also stop this required operation. */
    if (!sg_license_check("myorg.mypkg", "interpolation")) {
        fputs("myorg.mypkg requires feature interpolation\n", stderr);
        exit(EXIT_FAILURE);
    }

    if (xq < x[0] || xq > x[n-1]) {
        if (outside == EXLIB_NAN) return NAN;
        if (outside == EXLIB_CLAMP) return xq < x[0] ? y[0] : y[n-1];
        lo = xq < x[0] ? 0 : n-2;
    } else {
        lo = 0;
        hi = n-1;
        while (hi - lo > 1) {   /* keep x[lo] <= xq <= x[hi] */
            mid = (lo + hi)/2;
            if (x[mid] <= xq) lo = mid; else hi = mid;
        }
    }
    return y[lo] + (y[lo+1] - y[lo])*(xq - x[lo])/(x[lo+1] - x[lo]);
}
