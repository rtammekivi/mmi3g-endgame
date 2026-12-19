#include "gen.h"
#include "rt.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#ifdef J2C_HAS_com_ibm_oti_util_math_BigInteger
typedef struct {
    int neg;
    int n;
    uint32_t *d;
} Big;

static void trim(Big *b)
{
    while (b->n && !b->d[b->n - 1]) b->n--;
    if (!b->n) b->neg = 0;
}

static int load(jobj a, Big *b)
{
    jint w = J2C_ALEN(a), i;
    const jlong *s = (const jlong *)J2C_ADATA(a);
    uint32_t carry = 1;
    b->n = 2 * w;
    b->d = calloc(b->n + 1, sizeof(uint32_t));
    if (!b->d) return 0;
    for (i = 0; i < w; i++) {
        b->d[2 * i] = (uint32_t)(uint64_t)s[i];
        b->d[2 * i + 1] = (uint32_t)((uint64_t)s[i] >> 32);
    }
    b->neg = w && s[w - 1] < 0;
    if (b->neg)
        for (i = 0; i < b->n; i++) {
            uint64_t v = (uint64_t)(uint32_t)~b->d[i] + carry;
            b->d[i] = (uint32_t)v;
            carry = (uint32_t)(v >> 32);
        }
    trim(b);
    return 1;
}

static jobj store(J2cThread *t, Big *b)
{
    int words, i;
    uint32_t carry = 1;
    jobj r;
    jlong *o;
    trim(b);
    words = b->n / 2 + 1;
    r = j2c_newarray(t, &j2c_prim_J, words);
    if (!r) return 0;
    o = (jlong *)J2C_ADATA(r);
    for (i = 0; i < words; i++) {
        uint32_t lo = 2 * i < b->n ? b->d[2 * i] : 0, hi = 2 * i + 1 < b->n ? b->d[2 * i + 1] : 0;
        if (b->neg) {
            uint64_t v = (uint64_t)(uint32_t)~lo + carry;
            lo = (uint32_t)v;
            carry = (uint32_t)(v >> 32);
            v = (uint64_t)(uint32_t)~hi + carry;
            hi = (uint32_t)v;
            carry = (uint32_t)(v >> 32);
        }
        o[i] = (jlong)((uint64_t)hi << 32 | lo);
    }
    while (words >= 2 && ((o[words - 1] == 0 && o[words - 2] >= 0) || (o[words - 1] == -1 && o[words - 2] < 0)))
        words--;
    if (words < J2C_ALEN(r)) {
        jobj s;
        volatile jobj keep = r;
        s = j2c_newarray(t, &j2c_prim_J, words);
        if (!s) return 0;
        memcpy(J2C_ADATA(s), J2C_ADATA(keep), words * sizeof(jlong));
        r = s;
    }
    return r;
}

static int mcmp(const Big *a, const Big *b)
{
    int i;
    if (a->n != b->n) return a->n < b->n ? -1 : 1;
    for (i = a->n - 1; i >= 0; i--)
        if (a->d[i] != b->d[i]) return a->d[i] < b->d[i] ? -1 : 1;
    return 0;
}

static int alloc(Big *r, int n)
{
    r->neg = 0;
    r->n = n;
    r->d = calloc(n + 1, sizeof(uint32_t));
    return r->d != 0;
}

static int madd(const Big *a, const Big *b, Big *r)
{
    int n = (a->n > b->n ? a->n : b->n) + 1, i;
    uint64_t c = 0;
    if (!alloc(r, n)) return 0;
    for (i = 0; i < n; i++) {
        c += (uint64_t)(i < a->n ? a->d[i] : 0) + (i < b->n ? b->d[i] : 0);
        r->d[i] = (uint32_t)c;
        c >>= 32;
    }
    return 1;
}

static int msub(const Big *a, const Big *b, Big *r)
{
    int i;
    int64_t c = 0;
    if (!alloc(r, a->n)) return 0;
    for (i = 0; i < a->n; i++) {
        c += (int64_t)a->d[i] - (i < b->n ? b->d[i] : 0);
        r->d[i] = (uint32_t)c;
        c = c < 0 ? -1 : 0;
    }
    return 1;
}

static int sadd(const Big *a, const Big *b, int bneg, Big *r)
{
    int ok;
    if (a->neg == bneg) {
        ok = madd(a, b, r);
        r->neg = a->neg;
    } else if (mcmp(a, b) >= 0) {
        ok = msub(a, b, r);
        r->neg = a->neg;
    } else {
        ok = msub(b, a, r);
        r->neg = bneg;
    }
    if (ok) trim(r);
    return ok;
}

static int mmul(const Big *a, const Big *b, Big *r)
{
    int i, j;
    if (!alloc(r, a->n + b->n)) return 0;
    for (i = 0; i < a->n; i++) {
        uint64_t c = 0;
        for (j = 0; j < b->n; j++) {
            c += (uint64_t)a->d[i] * b->d[j] + r->d[i + j];
            r->d[i + j] = (uint32_t)c;
            c >>= 32;
        }
        r->d[i + b->n] = (uint32_t)c;
    }
    r->neg = a->neg != b->neg;
    trim(r);
    return 1;
}

static int nlz(uint32_t x)
{
    int n = 0;
    if (!x) return 32;
    while (!(x & 0x80000000u)) {
        x <<= 1;
        n++;
    }
    return n;
}

static int mdiv(const Big *a, const Big *b, Big *q, Big *rem)
{
    int m = a->n, n = b->n, s, i, j;
    uint32_t *un, *vn;
    q->d = rem->d = 0;
    if (mcmp(a, b) < 0) {
        if (!alloc(q, 1) || !alloc(rem, m)) return 0;
        q->n = 0;
        memcpy(rem->d, a->d, m * sizeof(uint32_t));
        return 1;
    }
    if (!alloc(q, m - n + 1) || !alloc(rem, n)) return 0;
    if (n == 1) {
        uint64_t k = 0;
        for (j = m - 1; j >= 0; j--) {
            uint64_t v = (k << 32) | a->d[j];
            q->d[j] = (uint32_t)(v / b->d[0]);
            k = v % b->d[0];
        }
        rem->d[0] = (uint32_t)k;
        return 1;
    }
    s = nlz(b->d[n - 1]);
    vn = malloc(n * sizeof(uint32_t));
    un = malloc((m + 1) * sizeof(uint32_t));
    if (!vn || !un) {
        free(vn);
        free(un);
        return 0;
    }
    for (i = n - 1; i > 0; i--) vn[i] = (b->d[i] << s) | (s ? b->d[i - 1] >> (32 - s) : 0);
    vn[0] = b->d[0] << s;
    un[m] = s ? a->d[m - 1] >> (32 - s) : 0;
    for (i = m - 1; i > 0; i--) un[i] = (a->d[i] << s) | (s ? a->d[i - 1] >> (32 - s) : 0);
    un[0] = a->d[0] << s;
    for (j = m - n; j >= 0; j--) {
        uint64_t num = ((uint64_t)un[j + n] << 32) | un[j + n - 1];
        uint64_t qhat = num / vn[n - 1], rhat = num % vn[n - 1];
        int64_t k = 0, tt;
        while (qhat >= ((uint64_t)1 << 32) || qhat * vn[n - 2] > ((rhat << 32) | un[j + n - 2])) {
            qhat--;
            rhat += vn[n - 1];
            if (rhat >= ((uint64_t)1 << 32)) break;
        }
        for (i = 0; i < n; i++) {
            uint64_t p = qhat * vn[i];
            tt = (int64_t)un[i + j] - k - (int64_t)(p & 0xffffffffu);
            un[i + j] = (uint32_t)tt;
            k = (int64_t)(p >> 32) - (tt >> 32);
        }
        tt = (int64_t)un[j + n] - k;
        un[j + n] = (uint32_t)tt;
        q->d[j] = (uint32_t)qhat;
        if (tt < 0) {
            uint64_t c = 0;
            q->d[j]--;
            for (i = 0; i < n; i++) {
                c += (uint64_t)un[i + j] + vn[i];
                un[i + j] = (uint32_t)c;
                c >>= 32;
            }
            un[j + n] += (uint32_t)c;
        }
    }
    for (i = 0; i < n; i++) rem->d[i] = (un[i] >> s) | (s && i + 1 <= m ? (uint32_t)((uint64_t)un[i + 1] << (32 - s)) : 0);
    free(vn);
    free(un);
    return 1;
}

static int load2(J2cThread *t, jobj x, jobj y, Big *a, Big *b)
{
    a->d = b->d = 0;
    if (!x || !y) {
        j2c_throw_npe(t);
        return 0;
    }
    if (!load(x, a) || !load(y, b)) {
        free(a->d);
        free(b->d);
        j2c_throw_msg(t, &K_java_lang_OutOfMemoryError, 0);
        return 0;
    }
    return 1;
}

static jobj finish(J2cThread *t, Big *r, int ok, Big *a, Big *b)
{
    jobj o = 0;
    free(a->d);
    if (b) free(b->d);
    if (ok) o = store(t, r);
    else j2c_throw_msg(t, &K_java_lang_OutOfMemoryError, 0);
    free(r->d);
    return o;
}

jobj M_com_ibm_oti_util_math_BigInteger__addImpl___3J_3J_4_3J(J2cThread *t, jobj x, jobj y)
{
    Big a, b, r = {0, 0, 0};
    if (!load2(t, x, y, &a, &b)) return 0;
    return finish(t, &r, sadd(&a, &b, b.neg, &r), &a, &b);
}

jobj M_com_ibm_oti_util_math_BigInteger__subImpl___3J_3J_4_3J(J2cThread *t, jobj x, jobj y)
{
    Big a, b, r = {0, 0, 0};
    if (!load2(t, x, y, &a, &b)) return 0;
    return finish(t, &r, sadd(&a, &b, b.n ? !b.neg : 0, &r), &a, &b);
}

jobj M_com_ibm_oti_util_math_BigInteger__mulImpl___3J_3J_4_3J(J2cThread *t, jobj x, jobj y)
{
    Big a, b, r = {0, 0, 0};
    if (!load2(t, x, y, &a, &b)) return 0;
    return finish(t, &r, mmul(&a, &b, &r), &a, &b);
}

static jobj divrem(J2cThread *t, jobj x, jobj y, int want_rem)
{
    Big a, b, q, r;
    int ok;
    if (!load2(t, x, y, &a, &b)) return 0;
    if (!b.n) {
        free(a.d);
        free(b.d);
        j2c_throw_msg(t, &K_java_lang_ArithmeticException, "BigInteger divide by zero");
        return 0;
    }
    ok = mdiv(&a, &b, &q, &r);
    q.neg = a.neg != b.neg;
    r.neg = a.neg;
    if (want_rem) {
        free(q.d);
        return finish(t, &r, ok, &a, &b);
    }
    free(r.d);
    return finish(t, &q, ok, &a, &b);
}

jobj M_com_ibm_oti_util_math_BigInteger__divImpl___3J_3J_4_3J(J2cThread *t, jobj x, jobj y)
{
    return divrem(t, x, y, 0);
}

jobj M_com_ibm_oti_util_math_BigInteger__remImpl___3J_3J_4_3J(J2cThread *t, jobj x, jobj y)
{
    return divrem(t, x, y, 1);
}

jobj M_com_ibm_oti_util_math_BigInteger__negImpl___3J_4_3J(J2cThread *t, jobj x)
{
    Big a, r = {0, 0, 0};
    if (!x) {
        j2c_throw_npe(t);
        return 0;
    }
    if (!load(x, &a)) {
        j2c_throw_msg(t, &K_java_lang_OutOfMemoryError, 0);
        return 0;
    }
    r = a;
    r.neg = a.n ? !a.neg : 0;
    a.d = 0;
    return finish(t, &r, 1, &a, 0);
}

jobj M_com_ibm_oti_util_math_BigInteger__shlImpl___3JI_4_3J(J2cThread *t, jobj x, jint n)
{
    jint w, words, i, ws, bs;
    jlong sign, *s, *o;
    jobj r;
    volatile jobj keep = x;
    if (!x) {
        j2c_throw_npe(t);
        return 0;
    }
    w = J2C_ALEN(x);
    s = (jlong *)J2C_ADATA(x);
    sign = w && s[w - 1] < 0 ? -1 : 0;
    if (n >= 0) {
        ws = n / 64;
        bs = n % 64;
        words = w + ws + 1;
    } else {
        ws = (jint)(-(jlong)n / 64);
        bs = (jint)(-(jlong)n % 64);
        words = w - ws > 1 ? w - ws : 1;
    }
    r = j2c_newarray(t, &j2c_prim_J, words);
    if (!r) return 0;
    s = (jlong *)J2C_ADATA(keep);
    o = (jlong *)J2C_ADATA(r);
    for (i = 0; i < words; i++) {
        if (n >= 0) {
            jint k = i - ws;
            uint64_t cur = k >= 0 ? (uint64_t)(k < w ? s[k] : sign) : 0;
            uint64_t prev = k - 1 >= 0 ? (uint64_t)(k - 1 < w ? s[k - 1] : sign) : 0;
            o[i] = (jlong)(bs ? (cur << bs) | (prev >> (64 - bs)) : cur);
        } else {
            jint k = i + ws;
            uint64_t cur = (uint64_t)(k < w ? s[k] : sign), next = (uint64_t)(k + 1 < w ? s[k + 1] : sign);
            o[i] = (jlong)(bs ? (cur >> bs) | (next << (64 - bs)) : cur);
        }
    }
    while (words >= 2 && ((o[words - 1] == 0 && o[words - 2] >= 0) || (o[words - 1] == -1 && o[words - 2] < 0)))
        words--;
    if (words < J2C_ALEN(r)) {
        volatile jobj full = r;
        jobj c = j2c_newarray(t, &j2c_prim_J, words);
        if (!c) return 0;
        memcpy(J2C_ADATA(c), J2C_ADATA(full), words * sizeof(jlong));
        r = c;
    }
    return r;
}

jint M_com_ibm_oti_util_math_BigInteger__compImpl___3J_3J_4I(J2cThread *t, jobj x, jobj y)
{
    jint wa, wb, i;
    const jlong *a, *b;
    jlong sa, sb;
    if (!x || !y) {
        j2c_throw_npe(t);
        return 0;
    }
    wa = J2C_ALEN(x);
    wb = J2C_ALEN(y);
    a = (const jlong *)J2C_ADATA(x);
    b = (const jlong *)J2C_ADATA(y);
    sa = wa && a[wa - 1] < 0 ? -1 : 0;
    sb = wb && b[wb - 1] < 0 ? -1 : 0;
    if (sa != sb) return sa < sb ? -1 : 1;
    for (i = (wa > wb ? wa : wb) - 1; i >= 0; i--) {
        jlong u = i < wa ? a[i] : sa, v = i < wb ? b[i] : sb;
        if (u == v) continue;
        if (i == (wa > wb ? wa : wb) - 1) return u < v ? -1 : 1;
        return (uint64_t)u < (uint64_t)v ? -1 : 1;
    }
    return 0;
}
#endif
