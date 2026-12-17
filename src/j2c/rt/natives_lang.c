#include "gen.h"
#include "rt.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define STR(o) ((S_java_lang_String *)(o))
#define STR_CHARS(o) ((jchar *)J2C_ADATA(STR(o)->f_value) + STR(o)->f_offset)
#define VMCLASS(o) (((S_java_lang_Class *)(o))->vmclass)

jdouble M_java_lang_Math__acos__D_4D(J2cThread *t, jdouble x) { (void)t; return acos(x); }
jdouble M_java_lang_Math__asin__D_4D(J2cThread *t, jdouble x) { (void)t; return asin(x); }
jdouble M_java_lang_Math__atan__D_4D(J2cThread *t, jdouble x) { (void)t; return atan(x); }
jdouble M_java_lang_Math__atan2__DD_4D(J2cThread *t, jdouble y, jdouble x) { (void)t; return atan2(y, x); }
jdouble M_java_lang_Math__ceil__D_4D(J2cThread *t, jdouble x) { (void)t; return ceil(x); }
jdouble M_java_lang_Math__floor__D_4D(J2cThread *t, jdouble x) { (void)t; return floor(x); }
jdouble M_java_lang_Math__cos__D_4D(J2cThread *t, jdouble x) { (void)t; return cos(x); }
jdouble M_java_lang_Math__sin__D_4D(J2cThread *t, jdouble x) { (void)t; return sin(x); }
jdouble M_java_lang_Math__tan__D_4D(J2cThread *t, jdouble x) { (void)t; return tan(x); }
jdouble M_java_lang_Math__exp__D_4D(J2cThread *t, jdouble x) { (void)t; return exp(x); }
jdouble M_java_lang_Math__log__D_4D(J2cThread *t, jdouble x) { (void)t; return log(x); }
jdouble M_java_lang_Math__pow__DD_4D(J2cThread *t, jdouble x, jdouble y) { (void)t; return pow(x, y); }
jdouble M_java_lang_Math__rint__D_4D(J2cThread *t, jdouble x) { (void)t; return rint(x); }
jdouble M_java_lang_Math__IEEEremainder__DD_4D(J2cThread *t, jdouble x, jdouble y) { (void)t; return remainder(x, y); }

jint M_java_lang_Object__hashCode___4I(J2cThread *t, jobj o);

jint M_java_lang_System__identityHashCode__Ljava_lang_Object_2_4I(J2cThread *t, jobj o)
{
    return o ? M_java_lang_Object__hashCode___4I(t, o) : 0;
}

jobj M_java_security_AccessController__getProtectionDomains__I_4_3Ljava_lang_Object_2(J2cThread *t, jint depth)
{
    (void)depth;
    return j2c_newarray(t, &K_java_lang_Object, 1);
}

static void throw_iae(J2cThread *t)
{
    jobj e = j2c_new_IllegalArgumentException(t);
    if (e) t->exc = e;
}

static int range_ok(J2cThread *t, jobj a, jint from, jint to)
{
    if (!a) {
        j2c_throw_npe(t);
        return 0;
    }
    if (from > to) {
        throw_iae(t);
        return 0;
    }
    if (from < 0) {
        j2c_throw_aioobe(t, from);
        return 0;
    }
    if (to > J2C_ALEN(a)) {
        j2c_throw_aioobe(t, to);
        return 0;
    }
    return 1;
}

#define FILL(sig, T, PT)                                                                              \
    void M_java_util_Arrays__fillImpl___3##sig##II##sig##_4V(J2cThread *t, jobj a, jint from, jint to, PT v) \
    {                                                                                                 \
        jint i;                                                                                       \
        if (!range_ok(t, a, from, to)) return;                                                        \
        for (i = from; i < to; i++) J2C_AELEM(a, T, i) = (T)v;                                        \
    }
FILL(B, jbyte, jint)
FILL(S, jshort, jint)
FILL(C, jchar, jint)
FILL(I, jint, jint)
FILL(J, jlong, jlong)
FILL(F, jfloat, jfloat)
FILL(D, jdouble, jdouble)
FILL(Z, jboolean, jint)

void M_java_util_Arrays__fillImpl___3Ljava_lang_Object_2IILjava_lang_Object_2_4V(J2cThread *t, jobj a, jint from,
                                                                                    jint to, jobj v)
{
    jint i;
    if (!range_ok(t, a, from, to)) return;
    if (v && !j2c_subclass(v->cls, a->cls->elem)) {
        jobj e = j2c_new_ArrayStoreException(t);
        if (e) t->exc = e;
        return;
    }
    for (i = from; i < to; i++) J2C_AELEM(a, jobj, i) = v;
}

static int eq_prefix(jobj a, jobj b)
{
    if (a == b) return 1;
    if (!a || !b || J2C_ALEN(a) != J2C_ALEN(b)) return 0;
    return 2;
}

#define EQ(sig, T)                                                                         \
    jint M_java_util_Arrays__equalsImpl___3##sig##_3##sig##_4Z(J2cThread *t, jobj a, jobj b) \
    {                                                                                      \
        int r = eq_prefix(a, b);                                                           \
        (void)t;                                                                           \
        if (r != 2) return r;                                                              \
        return !memcmp(J2C_ADATA(a), J2C_ADATA(b), (size_t)J2C_ALEN(a) * sizeof(T));        \
    }
EQ(B, jbyte)
EQ(S, jshort)
EQ(C, jchar)
EQ(I, jint)
EQ(J, jlong)
EQ(Z, jboolean)

jint M_java_util_Arrays__equalsImpl___3F_3F_4Z(J2cThread *t, jobj a, jobj b)
{
    int r = eq_prefix(a, b);
    jint i;
    (void)t;
    if (r != 2) return r;
    for (i = 0; i < J2C_ALEN(a); i++) {
        jfloat x = J2C_AELEM(a, jfloat, i), y = J2C_AELEM(b, jfloat, i);
        if (x != x && y != y) continue;
        if (memcmp(&x, &y, sizeof x)) return 0;
    }
    return 1;
}

jint M_java_util_Arrays__equalsImpl___3D_3D_4Z(J2cThread *t, jobj a, jobj b)
{
    int r = eq_prefix(a, b);
    jint i;
    (void)t;
    if (r != 2) return r;
    for (i = 0; i < J2C_ALEN(a); i++) {
        jdouble x = J2C_AELEM(a, jdouble, i), y = J2C_AELEM(b, jdouble, i);
        if (x != x && y != y) continue;
        if (memcmp(&x, &y, sizeof x)) return 0;
    }
    return 1;
}

jint M_java_util_Arrays__equalsImpl___3Ljava_lang_Object_2_3Ljava_lang_Object_2_4Z(J2cThread *t, jobj a, jobj b)
{
    (void)t;
    (void)a;
    (void)b;
    j2c_fatal("Arrays.equalsImpl(Object[])");
    return 0;
}

jint M_com_ibm_oti_util_BinarySearch__binarySearch__Ljava_lang_String_2C_4I(J2cThread *t, jobj data, jint value)
{
    const jchar *u = STR_CHARS(data);
    jint low = 0, high = STR(data)->f_count - 1;
    (void)t;
    while (low <= high) {
        jint mid = (low + high) >> 1;
        jchar target = u[mid];
        if (value == target) return mid;
        if (value < target) high = mid - 1;
        else low = mid + 1;
    }
    return -1;
}

static void throw_nfe(J2cThread *t, jobj s)
{
    jobj e;
    if (t->exc) return;
    e = j2c_new_NumberFormatException(t, s);
    if (e) t->exc = e;
}

static char *ascii(jobj s, int extra)
{
    jint n = STR(s)->f_count, i;
    char *b = malloc(n + extra + 1);
    for (i = 0; i < n; i++) b[i] = STR_CHARS(s)[i] < 128 ? (char)STR_CHARS(s)[i] : '?';
    b[n] = 0;
    return b;
}

jdouble M_com_ibm_oti_util_FloatingPointParser__parseDblImpl__Ljava_lang_String_2I_4D(J2cThread *t, jobj s, jint e)
{
    char *b = ascii(s, 16), *end;
    size_t n = strlen(b);
    double d;
    sprintf(b + n, "e%d", (int)e);
    d = strtod(b, &end);
    if (n == 0 || *end) {
        free(b);
        throw_nfe(t, s);
        return 0;
    }
    free(b);
    return d;
}

jfloat M_com_ibm_oti_util_FloatingPointParser__parseFltImpl__Ljava_lang_String_2I_4F(J2cThread *t, jobj s, jint e)
{
    char *b = ascii(s, 16), *end;
    size_t n = strlen(b);
    float f;
    sprintf(b + n, "e%d", (int)e);
    f = strtof(b, &end);
    if (n == 0 || *end) {
        free(b);
        throw_nfe(t, s);
        return 0;
    }
    free(b);
    return f;
}

#define BL 80
typedef struct Big {
    int n;
    uint32_t d[BL];
} Big;

static void big_set(Big *a, uint64_t v)
{
    a->d[0] = (uint32_t)v;
    a->d[1] = (uint32_t)(v >> 32);
    a->n = a->d[1] ? 2 : a->d[0] ? 1 : 0;
}

static void big_trim(Big *a)
{
    while (a->n && !a->d[a->n - 1]) a->n--;
}

static void big_shl(Big *a, int s)
{
    int w = s / 32, b = s % 32, i;
    if (!a->n) return;
    a->d[a->n] = 0;
    for (i = a->n; i >= 0; i--) {
        uint32_t hi = a->d[i], lo = i ? a->d[i - 1] : 0;
        a->d[i + w] = b ? (hi << b) | (lo >> (32 - b)) : hi;
    }
    for (i = 0; i < w; i++) a->d[i] = 0;
    a->n += w + 1;
    big_trim(a);
}

static void big_mul(Big *a, uint32_t m)
{
    uint64_t c = 0;
    int i;
    for (i = 0; i < a->n; i++) {
        c += (uint64_t)a->d[i] * m;
        a->d[i] = (uint32_t)c;
        c >>= 32;
    }
    if (c) a->d[a->n++] = (uint32_t)c;
}

static void big_pow10(Big *a, int k)
{
    while (k >= 9) {
        big_mul(a, 1000000000u);
        k -= 9;
    }
    while (k-- > 0) big_mul(a, 10);
}

static int big_cmp(const Big *a, const Big *b)
{
    int i;
    if (a->n != b->n) return a->n < b->n ? -1 : 1;
    for (i = a->n - 1; i >= 0; i--)
        if (a->d[i] != b->d[i]) return a->d[i] < b->d[i] ? -1 : 1;
    return 0;
}

static void big_add(Big *r, const Big *a, const Big *b)
{
    uint64_t c = 0;
    int i, n = a->n > b->n ? a->n : b->n;
    for (i = 0; i < n; i++) {
        c += (uint64_t)(i < a->n ? a->d[i] : 0) + (i < b->n ? b->d[i] : 0);
        r->d[i] = (uint32_t)c;
        c >>= 32;
    }
    r->n = n;
    if (c) r->d[r->n++] = (uint32_t)c;
}

static void big_sub(Big *a, const Big *b)
{
    int64_t c = 0;
    int i;
    for (i = 0; i < a->n; i++) {
        c += (int64_t)a->d[i] - (i < b->n ? b->d[i] : 0);
        a->d[i] = (uint32_t)c;
        c >>= 32;
    }
    big_trim(a);
}

#ifdef J2C_HAS_com_ibm_oti_util_NumberConverter
void M_com_ibm_oti_util_NumberConverter__bigIntDigitGeneratorInstImpl__JIZZI_4V(J2cThread *t, jobj self, jlong f,
                                                                                jint e, jint denorm, jint mzero,
                                                                                jint p)
{
    S_com_ibm_oti_util_NumberConverter *nc = (S_com_ibm_oti_util_NumberConverter *)self;
    Big R, S, M, tmp, Si[4];
    int k, low, high, U, i;
    jint *ua = (jint *)J2C_ADATA(nc->f_uArray);
    (void)t;
    if (e >= 0) {
        big_set(&M, 1);
        big_shl(&M, e);
        big_set(&R, (uint64_t)f);
        if (!mzero) {
            big_shl(&R, e + 1);
            big_set(&S, 2);
        } else {
            big_shl(&R, e + 2);
            big_set(&S, 4);
        }
    } else {
        big_set(&M, 1);
        big_set(&R, (uint64_t)f);
        big_set(&S, 1);
        if (denorm || !mzero) {
            big_shl(&R, 1);
            big_shl(&S, 1 - e);
        } else {
            big_shl(&R, 2);
            big_shl(&S, 2 - e);
        }
    }
    k = (int)ceil((e + p - 1) * (log(2.0) / log(10.0)) - 1e-10);
    if (k > 0) big_pow10(&S, k);
    else if (k < 0) {
        big_pow10(&R, -k);
        big_pow10(&M, -k);
    }
    big_add(&tmp, &R, &M);
    if (big_cmp(&tmp, &S) > 0) nc->f_firstK = k;
    else {
        nc->f_firstK = k - 1;
        big_mul(&R, 10);
        big_mul(&M, 10);
    }
    nc->f_getCount = nc->f_setCount = 0;
    for (i = 0; i < 4; i++) {
        Si[i] = S;
        big_shl(&Si[i], i);
    }
    for (;;) {
        U = 0;
        for (i = 3; i >= 0; i--)
            if (big_cmp(&R, &Si[i]) >= 0) {
                big_sub(&R, &Si[i]);
                U += 1 << i;
            }
        low = big_cmp(&R, &M) < 0;
        big_add(&tmp, &R, &M);
        high = big_cmp(&tmp, &S) > 0;
        if (low || high) break;
        big_mul(&R, 10);
        big_mul(&M, 10);
        ua[nc->f_setCount++] = U;
    }
    if (low && !high) ua[nc->f_setCount++] = U;
    else if (high && !low) ua[nc->f_setCount++] = U + 1;
    else {
        tmp = R;
        big_shl(&tmp, 1);
        ua[nc->f_setCount++] = big_cmp(&tmp, &S) < 0 ? U : U + 1;
    }
}
#endif

jobj M_com_ibm_oti_util_Util__convertUTF8___3BII_4Ljava_lang_String_2(J2cThread *t, jobj b, jint off, jint len)
{
    (void)t;
    (void)b;
    (void)off;
    (void)len;
    return 0;
}

jint M_java_lang_J9VMInternals__getInitStatus__Ljava_lang_Class_2_4I(J2cThread *t, jobj c)
{
    (void)t;
    switch (VMCLASS(c)->init_state) {
    case 2: return 1;
    case 3: return 2;
    }
    return 0;
}

jint M_java_lang_J9VMInternals__getInitThread__Ljava_lang_Class_2_4Z(J2cThread *t, jobj c)
{
    return VMCLASS(c)->init_thread == t;
}

void M_java_lang_J9VMInternals__setInitThread__Ljava_lang_Class_2_4V(J2cThread *t, jobj c) { (void)t; (void)c; }
void M_java_lang_J9VMInternals__setInitStatusImpl__Ljava_lang_Class_2I_4V(J2cThread *t, jobj c, jint s)
{
    (void)t;
    (void)c;
    (void)s;
}
void M_java_lang_J9VMInternals__sendClassPrepareEvent__Ljava_lang_Class_2_4V(J2cThread *t, jobj c) { (void)t; (void)c; }
void M_java_lang_J9VMInternals__verifyImpl__Ljava_lang_Class_2_4V(J2cThread *t, jobj c) { (void)t; (void)c; }
void M_java_lang_J9VMInternals__initializeImpl__Ljava_lang_Class_2_4V(J2cThread *t, jobj c)
{
    j2c_init_class(t, VMCLASS(c));
}

jobj M_java_util_TimeZone__getCustomTimeZone___3I_3Z_4Ljava_lang_String_2(J2cThread *t, jobj ints, jobj ok)
{
    const char *tz = getenv("TZ");
    if (!tz || !*tz) return j2c_string_utf8(t, "GMT");
    tzset();
    J2C_AELEM(ints, jint, 0) = (jint)(-timezone * 1000);
    J2C_AELEM(ints, jint, 1) = 0;
    J2C_AELEM(ok, jboolean, 0) = 1;
    return j2c_string_utf8(t, tzname[0]);
}

jobj M_java_lang_reflect_Array__newArrayImpl__Ljava_lang_Class_2I_4Ljava_lang_Object_2(J2cThread *t, jobj c, jint n)
{
    return j2c_newarray(t, VMCLASS(c), n);
}

jobj M_java_lang_Class__getSuperclass___4Ljava_lang_Class_2(J2cThread *t, jobj c)
{
    J2cClass *k = VMCLASS(c);
    if (k->flags & (J2C_INTERFACE | J2C_PRIMITIVE) || !k->super) return 0;
    return j2c_class_object(t, k->super);
}

jint M_java_lang_Class__isAssignableFrom__Ljava_lang_Class_2_4Z(J2cThread *t, jobj c, jobj o)
{
    if (!o) {
        j2c_throw_npe(t);
        return 0;
    }
    if (VMCLASS(c)->flags & J2C_PRIMITIVE || VMCLASS(o)->flags & J2C_PRIMITIVE) return c == o;
    return j2c_subclass(VMCLASS(o), VMCLASS(c));
}

jint M_java_lang_Class__isInstance__Ljava_lang_Object_2_4Z(J2cThread *t, jobj c, jobj o)
{
    (void)t;
    if (!o || VMCLASS(c)->flags & J2C_PRIMITIVE) return 0;
    return j2c_instanceof(o, VMCLASS(c));
}

jobj M_java_lang_Class__getInterfaces___4_3Ljava_lang_Class_2(J2cThread *t, jobj c)
{
    J2cClass *k = VMCLASS(c);
    const J2cClass *const *direct = k->direct;
    int n = 0, i;
    jobj a;
    while (direct && direct[n]) n++;
    a = j2c_newarray(t, &K_java_lang_Class, n);
    if (!a) return 0;
    t->keep[3] = a;
    for (i = 0; i < n; i++) {
        jobj o = j2c_class_object(t, (J2cClass *)direct[i]);
        if (!o) break;
        J2C_AELEM(a, jobj, i) = o;
    }
    t->keep[3] = 0;
    return t->exc ? 0 : a;
}
