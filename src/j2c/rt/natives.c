#include "gen.h"
#include "rt.h"
#include <errno.h>
#ifdef __GLIBC__
#include <execinfo.h>
#endif
#include <fcntl.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <unistd.h>


#define STR(o) ((S_java_lang_String *)(o))
#define STR_CHARS(o) ((jchar *)J2C_ADATA(STR(o)->f_value) + STR(o)->f_offset)
#define VMCLASS(o) (((S_java_lang_Class *)(o))->vmclass)

static void throw_obj(J2cThread *t, jobj e)
{
    if (e) t->exc = e;
}


static uint32_t hash_seed = 0x2545F491u;
static pthread_mutex_t hash_lock = PTHREAD_MUTEX_INITIALIZER;

jint M_java_lang_Object__hashCode___4I(J2cThread *t, jobj o)
{
    (void)t;
    if (o->hash) return (jint)o->hash;
    pthread_mutex_lock(&hash_lock);
    while (!o->hash) {
        hash_seed ^= hash_seed << 13;
        hash_seed ^= hash_seed >> 17;
        hash_seed ^= hash_seed << 5;
        o->hash = hash_seed & 0x7fffffff;
    }
    pthread_mutex_unlock(&hash_lock);
    return (jint)o->hash;
}

jobj M_java_lang_Object__getClass___4Ljava_lang_Class_2(J2cThread *t, jobj o)
{
    return j2c_class_object(t, o->cls);
}

jobj M_java_lang_Object__clone___4Ljava_lang_Object_2(J2cThread *t, jobj o)
{
    J2cClass *c = o->cls;
    size_t size;
    jobj r;
    if (c->flags & J2C_ARRAY) {
        size = sizeof(J2cArray) + (size_t)J2C_ALEN(o) * c->esize;
    } else {
        if (!j2c_subclass(c, &K_java_lang_Cloneable)) {
            throw_obj(t, j2c_new_CloneNotSupportedException(t));
            return 0;
        }
        size = c->size;
    }
    r = j2c_alloc(t, size);
    if (!r) return 0;
    memcpy(r, o, size);
    r->lock = 0;
    r->hash = 0;
    return r;
}

jint M_java_lang_String__hashCodeImpl___4I(J2cThread *t, jobj s)
{
    const jchar *u = STR_CHARS(s);
    jint n = STR(s)->f_count, i;
    uint32_t h = 0;
    (void)t;
    for (i = 0; i < n; i++) h = h * 31 + u[i];
    return (jint)h;
}

jint M_java_lang_String__indexOf__II_4I(J2cThread *t, jobj s, jint c, jint start)
{
    const jchar *u = STR_CHARS(s);
    jint n = STR(s)->f_count, i;
    (void)t;
    if (start < 0) start = 0;
    for (i = start; i < n; i++)
        if (u[i] == c) return i;
    return -1;
}

jint M_java_lang_String__lastIndexOf__II_4I(J2cThread *t, jobj s, jint c, jint start)
{
    const jchar *u = STR_CHARS(s);
    jint n = STR(s)->f_count, i;
    (void)t;
    if (start >= n) start = n - 1;
    for (i = start; i >= 0; i--)
        if (u[i] == c) return i;
    return -1;
}

jint M_java_lang_String__regionMatches__ILjava_lang_String_2II_4Z(J2cThread *t, jobj s, jint off, jobj o, jint ooff,
                                                                  jint len)
{
    if (!o) {
        j2c_throw_npe(t);
        return 0;
    }
    if (ooff < 0 || off < 0 || len > STR(s)->f_count - off || len > STR(o)->f_count - ooff) return 0;
    if (len <= 0) return 1;
    return !memcmp(STR_CHARS(s) + off, STR_CHARS(o) + ooff, len * sizeof(jchar));
}

#ifdef J2C_HAS_java_lang_String
jobj M_java_lang_String__intern___4Ljava_lang_String_2(J2cThread *t, jobj s)
{
    return j2c_intern(t, s);
}
#endif

void M_java_lang_System__arraycopy__Ljava_lang_Object_2ILjava_lang_Object_2II_4V(J2cThread *t, jobj src, jint sp,
                                                                                 jobj dst, jint dp, jint n)
{
    J2cClass *sc, *dc;
    if (!src || !dst) {
        j2c_throw_npe(t);
        return;
    }
    sc = src->cls;
    dc = dst->cls;
    if (!(sc->flags & J2C_ARRAY) || !(dc->flags & J2C_ARRAY)) {
        throw_obj(t, j2c_new_ArrayStoreException(t));
        return;
    }
    if ((sc->elem->flags & J2C_PRIMITIVE) || (dc->elem->flags & J2C_PRIMITIVE)) {
        if (sc->elem != dc->elem) {
            throw_obj(t, j2c_new_ArrayStoreException(t));
            return;
        }
    }
    if (n < 0 || sp < 0 || dp < 0 || sp > J2C_ALEN(src) - n || dp > J2C_ALEN(dst) - n) {
        throw_obj(t, j2c_new_ArrayIndexOutOfBoundsException(t, 0));
        return;
    }
    if ((sc->elem->flags & J2C_PRIMITIVE) || j2c_subclass(sc->elem, dc->elem)) {
        int es = sc->esize;
        memmove((char *)J2C_ADATA(dst) + (size_t)dp * es, (char *)J2C_ADATA(src) + (size_t)sp * es, (size_t)n * es);
        return;
    }
    {
        jint i;
        jobj *s = (jobj *)J2C_ADATA(src) + sp, *d = (jobj *)J2C_ADATA(dst) + dp;
        for (i = 0; i < n; i++) {
            if (s[i] && !j2c_subclass(s[i]->cls, dc->elem)) {
                throw_obj(t, j2c_new_ArrayStoreException(t));
                return;
            }
            d[i] = s[i];
        }
    }
}

jobj M_java_lang_System__getEncoding__I_4Ljava_lang_String_2(J2cThread *t, jint which)
{
    switch (which) {
    case 0:
    case 1:
        return j2c_string_utf8(t, "ISO8859_1");
    }
    return 0;
}



jobj M_java_lang_Throwable__fillInStackTrace___4Ljava_lang_Throwable_2(J2cThread *t, jobj e)
{
#ifdef __GLIBC__
    static int trace = -1;
    if (trace < 0) trace = getenv("J2C_TRACE") != 0;
    if (trace) {
        void *pc[24];
        int n = backtrace(pc, 24);
        fprintf(stderr, "j2c: new %s\n", e->cls->name);
        backtrace_symbols_fd(pc + 1, n - 1, 2);
    }
#else
    static int trace = -1;
    if (trace < 0) trace = getenv("J2C_TRACE") != 0;
    if (trace) {
        extern char _start[], etext[];
        int n = 0;
        unsigned long *p = (unsigned long *)&n;
        fprintf(stderr, "j2c: new %s", e->cls->name);
        for (int i = 0; i < 1024 && n < 40 && (char *)(p + i + 1) <= t->top; i++)
            if (p[i] >= (unsigned long)_start && p[i] < (unsigned long)etext) {
                fprintf(stderr, " %lx", p[i]);
                n++;
            }
        fputc('\n', stderr);
    }
#endif
    (void)t;
    return e;
}

#ifdef J2C_HAS_java_lang_StackTraceElement
jobj M_java_lang_Throwable__getStackTraceImpl___4_3Ljava_lang_StackTraceElement_2(J2cThread *t, jobj e)
{
    (void)e;
    return j2c_newarray(t, &K_java_lang_StackTraceElement, 0);
}
#endif

extern J2cClass *j2c_all_classes[];

jobj M_java_lang_Class__forNameImpl__Ljava_lang_String_2ZLjava_lang_ClassLoader_2_4Ljava_lang_Class_2(
    J2cThread *t, jobj name, jint init, jobj loader)
{
    J2cClass *c = j2c_class_named(name);
    (void)loader;
    if (c && (c->flags & J2C_PRIMITIVE)) c = 0;
    if (c) {
        if (init) {
            j2c_init_class(t, c);
            if (t->exc) return 0;
        }
        return j2c_class_object(t, c);
    }
    throw_obj(t, j2c_new_ClassNotFoundException(t, name));
    return 0;
}

jint M_java_lang_Class__getClassDepth___4I(J2cThread *t, jobj c)
{
    J2cClass *k = VMCLASS(c)->super;
    jint d = 0;
    (void)t;
    for (; k; k = k->super) d++;
    return d;
}


jobj M_java_lang_Class__getComponentType___4Ljava_lang_Class_2(J2cThread *t, jobj c)
{
    J2cClass *k = VMCLASS(c);
    return (k->flags & J2C_ARRAY) ? j2c_class_object(t, k->elem) : 0;
}

jint M_java_lang_Class__getModifiers___4I(J2cThread *t, jobj c)
{
    (void)t;
    return VMCLASS(c)->access & 0x7631;
}

jobj M_java_lang_Class__getNameImpl___4Ljava_lang_String_2(J2cThread *t, jobj c)
{
    J2cClass *k = VMCLASS(c);
    if (k->flags & J2C_ARRAY) {
        char buf[512], *p;
        snprintf(buf, sizeof buf, "%s", k->name);
        for (p = buf; *p; p++)
            if (*p == '/') *p = '.';
        return j2c_string_utf8(t, buf);
    }
    return j2c_string_utf8(t, k->name);
}

jint M_java_lang_Class__isArray___4Z(J2cThread *t, jobj c)
{
    (void)t;
    return (VMCLASS(c)->flags & J2C_ARRAY) != 0;
}

jint M_java_lang_Class__isPrimitive___4Z(J2cThread *t, jobj c)
{
    (void)t;
    return (VMCLASS(c)->flags & J2C_PRIMITIVE) != 0;
}





void M_com_ibm_oti_vm_VM__dumpString__Ljava_lang_String_2_4V(J2cThread *t, jobj s)
{
    jint n, i;
    char small[256], *b;
    if (!s) return;
    n = STR(s)->f_count;
    b = n <= (jint)sizeof small ? small : malloc(n);
    if (!b) return;
    for (i = 0; i < n; i++) b[i] = (char)(STR_CHARS(s)[i] & 0xff);
    j2c_enter_native(t);
    fwrite(b, 1, n, stdout);
    fflush(stdout);
    j2c_leave_native(t);
    if (b != small) free(b);
}

jint M_com_ibm_oti_io_NativeCharacterConverter__supportsNativeCharConv___4Z(J2cThread *t)
{
    (void)t;
    return 0;
}

jint M_com_ibm_oti_util_BinarySearch__binarySearchRange__Ljava_lang_String_2C_4I(J2cThread *t, jobj data, jint value)
{
    const jchar *u = STR_CHARS(data);
    jint low = 0, high = STR(data)->f_count - 1, mid = 0;
    jchar middle = 0;
    (void)t;
    while (low <= high) {
        mid = (low + high) >> 1;
        middle = u[mid];
        if (value == middle) return mid;
        if (value < middle) high = mid - 1;
        else low = mid + 1;
    }
    return mid - (value < middle ? 1 : 0);
}

void M_java_security_AccessController__initializeInternal___4V(J2cThread *t) { (void)t; }
void M_java_lang_ref_Reference__initReferenceImpl__Ljava_lang_Object_2_4V(J2cThread *t, jobj r, jobj o)
{
    (void)t;
    ((S_java_lang_ref_Reference *)r)->f_referent = o;
}











#ifdef J2C_HAS_java_lang_Float
jint M_java_lang_Float__floatToIntBits__F_4I(J2cThread *t, jfloat f)
{
    union { jfloat f; jint i; } u;
    (void)t;
    if (f != f) return 0x7fc00000;
    u.f = f;
    return u.i;
}

jint M_java_lang_Float__floatToRawIntBits__F_4I(J2cThread *t, jfloat f)
{
    union { jfloat f; jint i; } u;
    (void)t;
    u.f = f;
    return u.i;
}

jfloat M_java_lang_Float__intBitsToFloat__I_4F(J2cThread *t, jint i)
{
    union { jfloat f; jint i; } u;
    (void)t;
    u.i = i;
    return u.f;
}
#endif

#ifdef J2C_HAS_java_lang_Double
jlong M_java_lang_Double__doubleToLongBits__D_4J(J2cThread *t, jdouble d)
{
    union { jdouble d; jlong l; } u;
    (void)t;
    if (d != d) return 0x7ff8000000000000LL;
    u.d = d;
    return u.l;
}

jlong M_java_lang_Double__doubleToRawLongBits__D_4J(J2cThread *t, jdouble d)
{
    union { jdouble d; jlong l; } u;
    (void)t;
    u.d = d;
    return u.l;
}

jdouble M_java_lang_Double__longBitsToDouble__J_4D(J2cThread *t, jlong l)
{
    union { jdouble d; jlong l; } u;
    (void)t;
    u.l = l;
    return u.d;
}
#endif

jlong M_java_lang_System__currentTimeMillis___4J(J2cThread *t)
{
    struct timeval tv;
    (void)t;
    gettimeofday(&tv, 0);
    return (jlong)tv.tv_sec * 1000 + tv.tv_usec / 1000;
}

jdouble M_java_lang_Math__sqrt__D_4D(J2cThread *t, jdouble x)
{
    (void)t;
    return sqrt(x);
}

jobj M_java_lang_Class__newInstanceImpl___4Ljava_lang_Object_2(J2cThread *t, jobj co)
{
    J2cClass *c = VMCLASS(co);
    jobj o;
    if (!c->ctor0 || (c->flags & (J2C_INTERFACE | J2C_ABSTRACT | J2C_ARRAY | J2C_PRIMITIVE))) {
        throw_obj(t, j2c_new_InstantiationException(t, j2c_string_utf8(t, c->name)));
        return 0;
    }
    j2c_init_class(t, c);
    if (t->exc) return 0;
    o = j2c_new(t, c);
    if (!o) return 0;
    c->ctor0(t, o);
    return t->exc ? 0 : o;
}
