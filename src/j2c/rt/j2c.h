#ifndef J2C_H
#define J2C_H

#include <stdint.h>
#include <stddef.h>
#include <pthread.h>
#include <setjmp.h>

typedef int32_t jint;
typedef int64_t jlong;
typedef float jfloat;
typedef double jdouble;
typedef uint8_t jboolean;
typedef int8_t jbyte;
typedef uint16_t jchar;
typedef int16_t jshort;

typedef struct J2cClass J2cClass;
typedef struct J2cObject {
    J2cClass *cls;
    uint32_t lock;
    uint32_t hash;
} J2cObject;
typedef J2cObject *jobj;

typedef struct J2cArray {
    J2cObject hdr;
    jint length;
    jlong data[];
} J2cArray;

typedef struct J2cMonitor J2cMonitor;

typedef struct J2cThread {
    jobj exc;
    jobj jthread;
    jint oob;
    const void *jni;
    volatile int state;
    char *sp;
    char *top;
    jmp_buf regs;
    struct J2cThread *next;
    pthread_t pt;
    pthread_mutex_t wlock;
    pthread_cond_t wcond;
    int interrupted;
    int notified;
    J2cMonitor *wait_mon;
    struct J2cThread *wnext;
    int daemon;
    int id;
    jobj keep[4];
    jobj *jlocal;
    int njlocal, capjlocal;
    void (*body)(struct J2cThread *);
} J2cThread;

typedef struct J2cItab {
    J2cClass *iface;
    void **methods;
} J2cItab;

typedef struct J2cLitDesc {
    const jchar *units;
    int len;
} J2cLitDesc;

typedef union J2cValue {
    jint i;
    jlong j;
    jfloat f;
    jdouble d;
    jobj l;
} J2cValue;

typedef struct J2cMember {
    const char *name;
    const char *desc;
    int access;
    int vindex;
    void *fn;
    void (*inv)(struct J2cThread *t, void *fn, jobj r, jobj *a, J2cValue *v);
    void *addr;
    int offset;
} J2cMember;

#define J2C_INTERFACE 1
#define J2C_ABSTRACT 2
#define J2C_ARRAY 4
#define J2C_PRIMITIVE 8
#define J2C_WEAK 16
#define J2C_SOFT 32
#define J2C_FINALIZE 64

struct J2cClass {
    const char *name;
    J2cClass *super;
    int flags;
    int size;
    int access;
    void (*init)(struct J2cThread *);
    J2cClass **ifaces;
    int nifaces;
    J2cItab *itabs;
    int nitabs;
    void **vtable;
    J2cClass *elem;
    int esize;
    int init_state;
    jobj classobj;
    J2cClass *arrayclass;
    void (*ctor0)(struct J2cThread *, jobj);
    struct J2cThread *init_thread;
    const J2cClass *const *direct;
    const J2cMember *fields;
    int nfields;
    const J2cMember *methods;
    int nmethods;
};

#define J2C_LIKELY(x) __builtin_expect(!!(x), 1)
#define J2C_UNLIKELY(x) __builtin_expect(!!(x), 0)

extern volatile int j2c_gc_pending;
void j2c_safepoint(struct J2cThread *t);
#define J2C_POLL() do { if (J2C_UNLIKELY(j2c_gc_pending)) j2c_safepoint(t); } while (0)

#define J2C_CHK(l) do { if (J2C_UNLIKELY(t->exc != 0)) goto l; } while (0)
#define J2C_NULLCHK(o, l) do { if (J2C_UNLIKELY((o) == 0)) { j2c_throw_npe(t); goto l; } } while (0)
#define J2C_BOUNDS(a, i, l) do { if (J2C_UNLIKELY((uint32_t)(i) >= (uint32_t)((J2cArray *)(a))->length)) \
    { t->oob = (i); goto l; } } while (0)
#define J2C_DIVCHK(b, l) do { if (J2C_UNLIKELY((b) == 0)) { j2c_throw_div0(t); goto l; } } while (0)
#define J2C_INIT(c, l) do { if (J2C_UNLIKELY((c)->init_state != 2) && j2c_init_chk(t, c)) goto l; } while (0)
#define J2C_ALEN(a) (((J2cArray *)(a))->length)
#define J2C_ADATA(a) ((void *)((J2cArray *)(a))->data)
#define J2C_AELEM(a, T, i) (((T *)J2C_ADATA(a))[i])
#define J2C_VT(o) (((J2cObject *)(o))->cls->vtable)
#define J2C_LIT(n) (j2c_lits[n] ? j2c_lits[n] : j2c_make_lit(t, n))
#define J2C_ACLASS(n) (j2c_aclasses[n] ? j2c_aclasses[n] : j2c_make_aclass(t, n))

#define J2C_IADD(a, b) ((jint)((uint32_t)(a) + (uint32_t)(b)))
#define J2C_ISUB(a, b) ((jint)((uint32_t)(a) - (uint32_t)(b)))
#define J2C_IMUL(a, b) ((jint)((uint32_t)(a) * (uint32_t)(b)))
#define J2C_INEG(a) ((jint)(0u - (uint32_t)(a)))
#define J2C_IDIV(a, b) ((b) == -1 ? J2C_INEG(a) : (a) / (b))
#define J2C_IREM(a, b) ((b) == -1 ? 0 : (a) % (b))
#define J2C_IAND(a, b) ((a) & (b))
#define J2C_IOR(a, b) ((a) | (b))
#define J2C_IXOR(a, b) ((a) ^ (b))
#define J2C_ISHL(a, b) ((jint)((uint32_t)(a) << ((b) & 31)))
#define J2C_ISHR(a, b) ((a) >> ((b) & 31))
#define J2C_IUSHR(a, b) ((jint)((uint32_t)(a) >> ((b) & 31)))
#define J2C_LADD(a, b) ((jlong)((uint64_t)(a) + (uint64_t)(b)))
#define J2C_LSUB(a, b) ((jlong)((uint64_t)(a) - (uint64_t)(b)))
#define J2C_LMUL(a, b) ((jlong)((uint64_t)(a) * (uint64_t)(b)))
#define J2C_LNEG(a) ((jlong)(0ull - (uint64_t)(a)))
#define J2C_LDIV(a, b) ((b) == -1 ? J2C_LNEG(a) : (a) / (b))
#define J2C_LREM(a, b) ((b) == -1 ? 0 : (a) % (b))
#define J2C_LAND(a, b) ((a) & (b))
#define J2C_LOR(a, b) ((a) | (b))
#define J2C_LXOR(a, b) ((a) ^ (b))
#define J2C_LSHL(a, b) ((jlong)((uint64_t)(a) << ((b) & 63)))
#define J2C_LSHR(a, b) ((a) >> ((b) & 63))
#define J2C_LUSHR(a, b) ((jlong)((uint64_t)(a) >> ((b) & 63)))

static inline jfloat j2c_fbits(uint32_t v) { union { uint32_t i; jfloat f; } u; u.i = v; return u.f; }
static inline jdouble j2c_dbits(uint64_t v) { union { uint64_t i; jdouble d; } u; u.i = v; return u.d; }

static inline jint j2c_f2i(jfloat f) {
    if (f != f) return 0;
    if (f >= 2147483647.0f) return 2147483647;
    if (f <= -2147483648.0f) return (-2147483647 - 1);
    return (jint)f;
}
static inline jlong j2c_f2l(jfloat f) {
    if (f != f) return 0;
    if (f >= 9223372036854775807.0f) return INT64_MAX;
    if (f <= -9223372036854775808.0f) return INT64_MIN;
    return (jlong)f;
}
static inline jint j2c_d2i(jdouble d) {
    if (d != d) return 0;
    if (d >= 2147483647.0) return 2147483647;
    if (d <= -2147483648.0) return (-2147483647 - 1);
    return (jint)d;
}
static inline jlong j2c_d2l(jdouble d) {
    if (d != d) return 0;
    if (d >= 9223372036854775807.0) return INT64_MAX;
    if (d <= -9223372036854775808.0) return INT64_MIN;
    return (jlong)d;
}
static inline jint j2c_lcmp(jlong a, jlong b) { return a < b ? -1 : a > b; }
static inline jint j2c_fcmpl(jfloat a, jfloat b) { return a > b ? 1 : a == b ? 0 : -1; }
static inline jint j2c_fcmpg(jfloat a, jfloat b) { return a < b ? -1 : a == b ? 0 : 1; }
static inline jint j2c_dcmpl(jdouble a, jdouble b) { return a > b ? 1 : a == b ? 0 : -1; }
static inline jint j2c_dcmpg(jdouble a, jdouble b) { return a < b ? -1 : a == b ? 0 : 1; }
jfloat j2c_frem(jfloat a, jfloat b);
jdouble j2c_drem(jdouble a, jdouble b);

extern J2cClass j2c_prim_Z, j2c_prim_B, j2c_prim_C, j2c_prim_S, j2c_prim_I, j2c_prim_J, j2c_prim_F, j2c_prim_D,
    j2c_prim_V;
extern jobj j2c_lits[];
extern J2cClass *j2c_aclasses[];

jobj j2c_new(J2cThread *t, J2cClass *c);
jobj j2c_newarray(J2cThread *t, J2cClass *elem, jint n);
jobj j2c_multianewarray(J2cThread *t, J2cClass *arr, int ndims, const jint *dims);
J2cClass *j2c_array_class(J2cClass *elem);
J2cClass *j2c_make_aclass(J2cThread *t, int n);
jobj j2c_make_lit(J2cThread *t, int n);
jobj j2c_string(J2cThread *t, const jchar *units, int len);
jobj j2c_string_utf8(J2cThread *t, const char *s);
int j2c_instanceof(jobj o, J2cClass *c);
int j2c_subclass(J2cClass *s, J2cClass *c);
void **j2c_itable(J2cThread *t, jobj o, J2cClass *iface);
int j2c_aastore(J2cThread *t, jobj a, jint i, jobj v);
int j2c_checkcast(J2cThread *t, jobj o, J2cClass *c);
void j2c_init_class(J2cThread *t, J2cClass *c);
int j2c_init_chk(J2cThread *t, J2cClass *c);
jobj j2c_class_object(J2cThread *t, J2cClass *c);
void j2c_enter_native(J2cThread *t);
void j2c_leave_native(J2cThread *t);
void j2c_gc_collect(J2cThread *t);
void *j2c_alloc(J2cThread *t, size_t n);
void j2c_monitor_enter(J2cThread *t, jobj o);
void j2c_monitor_exit(J2cThread *t, jobj o);
void j2c_throw_npe(J2cThread *t);
void j2c_throw_aioobe(J2cThread *t, jint i);
void j2c_throw_div0(J2cThread *t);
void j2c_throw_cce(J2cThread *t, jobj o, J2cClass *c);
void j2c_throw_linkage(J2cThread *t, int kind, const char *what);
void j2c_unimplemented(J2cThread *t, const char *what);
void *j2c_jni_lookup(const char *name, const char *longname);
void j2c_throw_unsatisfied(J2cThread *t, const char *what);
void j2c_missing_method(void);
void j2c_fatal(const char *msg);

#endif
