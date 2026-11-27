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

void mp_clear_multi(mp_int *a, mp_int *b, mp_int *c, mp_int *d, mp_int *e, mp_int *f, mp_int *g, mp_int *h)
{
    if (a != NULL) mp_clear(a);
    if (b != NULL) mp_clear(b);
    if (c != NULL) mp_clear(c);
    if (d != NULL) mp_clear(d);
    if (e != NULL) mp_clear(e);
    if (f != NULL) mp_clear(f);
    if (g != NULL) mp_clear(g);
    if (h != NULL) mp_clear(h);
}
