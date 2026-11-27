/* LibTomMath, multiple-precision integer library -- Tom St Denis
 *
 * LibTomMath is a library that provides multiple-precision
 * integer arithmetic as well as number theoretic functionality.
 *
 * The library was designed directly after the MPI library by
 * Michael Fromberger but has been written from scratch with
 * additional optimizations in place.
 *
 * The library is free for all purposes without any express
 * guarantee it works.
 *
 * Tom St Denis, tomstdenis@iahu.ca, http://math.libtomcrypt.org
 */
#include "tommath.h"

int mp_init_multi(mp_int *a, mp_int *b, mp_int *c, mp_int *d, mp_int *e, mp_int *f, mp_int *g, mp_int *h)
{
    if (a != NULL && mp_init(a) != MP_OKAY) {
        mp_clear_multi(a, NULL, NULL, NULL, NULL, NULL, NULL, NULL);
        return MP_MEM;
    }
    if (b != NULL && mp_init(b) != MP_OKAY) {
        mp_clear_multi(a, b, NULL, NULL, NULL, NULL, NULL, NULL);
        return MP_MEM;
    }
    if (c != NULL && mp_init(c) != MP_OKAY) {
        mp_clear_multi(a, b, c, NULL, NULL, NULL, NULL, NULL);
        return MP_MEM;
    }
    if (d != NULL && mp_init(d) != MP_OKAY) {
        mp_clear_multi(a, b, c, d, NULL, NULL, NULL, NULL);
        return MP_MEM;
    }
    if (e != NULL && mp_init(e) != MP_OKAY) {
        mp_clear_multi(a, b, c, d, e, NULL, NULL, NULL);
        return MP_MEM;
    }
    if (f != NULL && mp_init(f) != MP_OKAY) {
        mp_clear_multi(a, b, c, d, e, f, NULL, NULL);
        return MP_MEM;
    }
    if (g != NULL && mp_init(g) != MP_OKAY) {
        mp_clear_multi(a, b, c, d, e, f, g, NULL);
        return MP_MEM;
    }
    if (h != NULL && mp_init(h) != MP_OKAY) {
        mp_clear_multi(a, b, c, d, e, f, g, h);
        return MP_MEM;
    }
    return MP_OKAY;
}
