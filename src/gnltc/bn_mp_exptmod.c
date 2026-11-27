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

int mp_exptmod (mp_int * G, mp_int * X, mp_int * P, mp_int * Y)
{
  mp_int  M, res;
  mp_digit buf, mp;
  int     err, bitcnt, digidx, y, first;

  if ((err = mp_montgomery_setup (P, &mp)) != MP_OKAY) {
    return err;
  }
  if ((err = mp_init_multi (&M, &res, NULL, NULL, NULL, NULL, NULL, NULL)) != MP_OKAY) {
    return err;
  }
  if ((err = mp_montgomery_calc_normalization (&res, P)) != MP_OKAY) {
    goto LBL_ERR;
  }
  if ((err = mp_mulmod (G, &res, P, &M)) != MP_OKAY) {
    goto LBL_ERR;
  }

  first = 0;
  digidx = X->used - 1;
  while (digidx != -1) {
    buf = X->dp[digidx--];
    bitcnt = DIGIT_BIT;
LBL_BIT:
    y = (buf >> (DIGIT_BIT - 1)) & 1;
    buf <<= 1;
    if (first == 0 && y == 0) {
      goto LBL_NEXT;
    }
    first = 1;
    if ((err = mp_mul (&res, &res, &res)) != MP_OKAY) {
      goto LBL_ERR;
    }
    if ((err = mp_montgomery_reduce (&res, P, mp)) != MP_OKAY) {
      goto LBL_ERR;
    }
    if (y == 1) {
      if ((err = mp_mul (&res, &M, &res)) != MP_OKAY) {
        goto LBL_ERR;
      }
      if ((err = mp_montgomery_reduce (&res, P, mp)) != MP_OKAY) {
        goto LBL_ERR;
      }
    }
LBL_NEXT:
    if (--bitcnt != 0) goto LBL_BIT;
  }

  if ((err = mp_montgomery_reduce (&res, P, mp)) != MP_OKAY) {
    goto LBL_ERR;
  }
  mp_exch (&res, Y);
LBL_ERR:
  mp_clear_multi (&res, &M, NULL, NULL, NULL, NULL, NULL, NULL);
  return err;
}
