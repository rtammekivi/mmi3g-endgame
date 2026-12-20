#include "gen.h"
#include "rt.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern const J2cLitDesc j2c_lit_desc[];
extern const char *const j2c_adesc[];
void j2c_main(J2cThread *t, jobj args);
jobj j2c_throwable_tostring(J2cThread *t, jobj e);

#define PRIM(n, l, c, size) J2cClass j2c_prim_##l = { n, 0, J2C_PRIMITIVE, 0, c, 0, 0, 0, 0, 0, 0, 0, size, 2 }
PRIM("boolean", Z, 'Z', 1);
PRIM("byte", B, 'B', 1);
PRIM("char", C, 'C', 2);
PRIM("short", S, 'S', 2);
PRIM("int", I, 'I', 4);
PRIM("long", J, 'J', 8);
PRIM("float", F, 'F', 4);
PRIM("double", D, 'D', 8);
PRIM("void", V, 'V', 0);

void j2c_fatal(const char *msg)
{
    fprintf(stderr, "j2c: fatal: %s\n", msg);
    exit(70);
}

void j2c_missing_method(void)
{
    j2c_fatal("call to a method the translator found unreachable");
}

void j2c_unimplemented(J2cThread *t, const char *what)
{
    fprintf(stderr, "j2c: native not implemented: %s\n", what);
    j2c_throw_unsatisfied(t, what);
}

jfloat j2c_frem(jfloat a, jfloat b) { return fmodf(a, b); }
jdouble j2c_drem(jdouble a, jdouble b) { return fmod(a, b); }

static void throw(J2cThread *t, jobj e)
{
    if (e) t->exc = e;
}

jobj j2c_new(J2cThread *t, J2cClass *c)
{
    J2cObject *o = j2c_alloc(t, c->size);
    if (o) {
        o->cls = c;
        if (c->flags & J2C_FINALIZE) j2c_gc_register_final(o);
    }
    return o;
}

static void desc_of(J2cClass *c, char *buf, size_t n)
{
    if (c->flags & J2C_PRIMITIVE)
        snprintf(buf, n, "%c", c->access);
    else if (c->flags & J2C_ARRAY)
        snprintf(buf, n, "%s", c->name);
    else
        snprintf(buf, n, "L%s;", c->name);
}

static pthread_mutex_t aclass_lock = PTHREAD_MUTEX_INITIALIZER;
static J2cClass *aclasses;

J2cClass *j2c_array_class(J2cClass *elem)
{
    static J2cClass *ifaces[3];
    J2cClass *a;
    char buf[512];
    if (elem->arrayclass) return elem->arrayclass;
    pthread_mutex_lock(&aclass_lock);
    if (elem->arrayclass) {
        pthread_mutex_unlock(&aclass_lock);
        return elem->arrayclass;
    }
    ifaces[0] = &K_java_lang_Cloneable;
    ifaces[1] = &K_java_io_Serializable;
    a = calloc(1, sizeof *a);
    buf[0] = '[';
    desc_of(elem, buf + 1, sizeof buf - 1);
    a->name = strdup(buf);
    a->super = &K_java_lang_Object;
    a->flags = J2C_ARRAY;
    a->size = sizeof(J2cArray);
    a->access = 0x411;
    a->ifaces = ifaces;
    a->nifaces = 2;
    a->direct = (const J2cClass *const *)ifaces;
    a->vtable = K_java_lang_Object.vtable;
    a->elem = elem;
    a->esize = (elem->flags & J2C_PRIMITIVE) ? elem->esize : (int)sizeof(jobj);
    a->init_state = 2;
    a->init_thread = (J2cThread *)aclasses;
    aclasses = a;
    elem->arrayclass = a;
    pthread_mutex_unlock(&aclass_lock);
    return a;
}

static J2cClass *class_by_name(const char *dotted)
{
    J2cClass **c;
    for (c = j2c_all_classes; *c; c++)
        if (!strcmp((*c)->name, dotted)) return *c;
    return 0;
}

J2cClass *j2c_class_by_desc(const char *d, int len)
{
    char buf[512];
    int i;
    if (d[0] == '[') {
        J2cClass *e = j2c_class_by_desc(d + 1, len - 1);
        return e ? j2c_array_class(e) : 0;
    }
    if (d[0] == 'L') {
        if (len - 2 >= (int)sizeof buf) return 0;
        for (i = 0; i < len - 2; i++) buf[i] = d[i + 1] == '/' ? '.' : d[i + 1];
        buf[i] = 0;
        return class_by_name(buf);
    }
    switch (d[0]) {
    case 'Z': return &j2c_prim_Z;
    case 'B': return &j2c_prim_B;
    case 'C': return &j2c_prim_C;
    case 'S': return &j2c_prim_S;
    case 'I': return &j2c_prim_I;
    case 'J': return &j2c_prim_J;
    case 'F': return &j2c_prim_F;
    case 'D': return &j2c_prim_D;
    }
    return 0;
}

J2cClass *j2c_make_aclass(J2cThread *t, int n)
{
    const char *d = j2c_adesc[n];
    J2cClass *c = j2c_class_by_desc(d, strlen(d));
    (void)t;
    if (!c) j2c_fatal(d);
    j2c_aclasses[n] = c;
    return c;
}

jobj j2c_newarray(J2cThread *t, J2cClass *elem, jint n)
{
    J2cClass *ac;
    J2cArray *a;
    if (n < 0) {
        jobj e = j2c_new_NegativeArraySizeException(t);
        if (e) t->exc = e;
        return 0;
    }
    ac = j2c_array_class(elem);
    a = j2c_alloc(t, sizeof(J2cArray) + (size_t)n * ac->esize);
    if (!a) return 0;
    a->hdr.cls = ac;
    a->length = n;
    return &a->hdr;
}

static jobj multi(J2cThread *t, J2cClass *ac, int ndims, const jint *dims)
{
    jobj a = j2c_newarray(t, ac->elem, dims[0]);
    jint i;
    if (!a || ndims == 1) return a;
    for (i = 0; i < dims[0]; i++) {
        jobj s = multi(t, ac->elem, ndims - 1, dims + 1);
        if (t->exc) return 0;
        J2C_AELEM(a, jobj, i) = s;
    }
    return a;
}

jobj j2c_multianewarray(J2cThread *t, J2cClass *ac, int ndims, const jint *dims)
{
    int i;
    for (i = 0; i < ndims; i++) {
        if (dims[i] < 0) {
            jobj e = j2c_new_NegativeArraySizeException(t);
            if (e) t->exc = e;
            return 0;
        }
    }
    return multi(t, ac, ndims, dims);
}

int j2c_subclass(J2cClass *s, J2cClass *c)
{
    int i;
    if (s == c || c == &K_java_lang_Object) return 1;
    if (c->flags & J2C_INTERFACE) {
        for (i = 0; i < s->nifaces; i++)
            if (s->ifaces[i] == c) return 1;
        return 0;
    }
    if (s->flags & J2C_ARRAY) {
        if (!(c->flags & J2C_ARRAY)) return 0;
        if ((s->elem->flags | c->elem->flags) & J2C_PRIMITIVE) return s->elem == c->elem;
        return j2c_subclass(s->elem, c->elem);
    }
    for (s = s->super; s; s = s->super)
        if (s == c) return 1;
    return 0;
}

int j2c_instanceof(jobj o, J2cClass *c)
{
    return j2c_subclass(o->cls, c);
}

void **j2c_itable(J2cThread *t, jobj o, J2cClass *iface)
{
    J2cClass *c = o->cls;
    int i;
    (void)t;
    for (i = 0; i < c->nitabs; i++)
        if (c->itabs[i].iface == iface) return c->itabs[i].methods;
    fprintf(stderr, "j2c: %s has no itable for %s\n", c->name, iface->name);
    j2c_fatal("interface dispatch");
    return 0;
}

int j2c_aastore(J2cThread *t, jobj a, jint i, jobj v)
{
    if (!a) {
        j2c_throw_npe(t);
        return 1;
    }
    if ((uint32_t)i >= (uint32_t)J2C_ALEN(a)) {
        j2c_throw_aioobe(t, i);
        return 1;
    }
    if (v && !j2c_subclass(v->cls, a->cls->elem)) {
        jobj e = j2c_new_ArrayStoreException(t);
        if (e) t->exc = e;
        return t->exc != 0;
    }
    J2C_AELEM(a, jobj, i) = v;
    return 0;
}

int j2c_checkcast(J2cThread *t, jobj o, J2cClass *c)
{
    if (!o || j2c_instanceof(o, c)) return 0;
    j2c_throw_cce(t, o, c);
    return 1;
}

int j2c_init_chk(J2cThread *t, J2cClass *c)
{
    j2c_init_class(t, c);
    return t->exc != 0;
}

void j2c_init_class(J2cThread *t, J2cClass *c)
{
    int st;
    if (c->init_state == 2) return;
    st = j2c_init_begin(t, c);
    if (st == 2 || st == 1) return;
    if (st == 3) {
        throw(t, j2c_new_NoClassDefFoundError(t, j2c_string_utf8(t, c->name)));
        return;
    }
    if (c->super && !(c->flags & J2C_INTERFACE)) {
        j2c_init_class(t, c->super);
        if (t->exc) {
            j2c_init_end(t, c, 3);
            return;
        }
    }
    if (c->init) c->init(t);
    if (t->exc) {
        jobj e = t->exc;
        if (!j2c_subclass(e->cls, &K_java_lang_Error)) {
            jobj w;
            t->exc = 0;
            t->keep[0] = e;
            w = j2c_new_ExceptionInInitializerError(t, e);
            t->keep[0] = 0;
            if (w) t->exc = w;
        }
        j2c_init_end(t, c, 3);
        return;
    }
    j2c_init_end(t, c, 2);
}

static pthread_mutex_t classobj_lock = PTHREAD_MUTEX_INITIALIZER;

jobj j2c_class_object(J2cThread *t, J2cClass *c)
{
    if (!c->classobj) {
        jobj o = j2c_new(t, &K_java_lang_Class);
        if (!o) return 0;
        ((S_java_lang_Class *)o)->vmclass = c;
        pthread_mutex_lock(&classobj_lock);
        if (!c->classobj) c->classobj = o;
        pthread_mutex_unlock(&classobj_lock);
    }
    return c->classobj;
}

void j2c_throw_npe(J2cThread *t) { throw(t, j2c_new_NullPointerException(t)); }
void j2c_throw_aioobe(J2cThread *t, jint i)
{
    char buf[16];
    snprintf(buf, sizeof buf, "%d", i);
    throw(t, j2c_new_ArrayIndexOutOfBoundsException(t, j2c_string_utf8(t, buf)));
}
void j2c_throw_div0(J2cThread *t) { throw(t, j2c_new_ArithmeticException(t, j2c_string_utf8(t, "/ by zero"))); }
void j2c_throw_cce(J2cThread *t, jobj o, J2cClass *c) { (void)o; (void)c; throw(t, j2c_new_ClassCastException(t)); }
void j2c_throw_linkage(J2cThread *t, int kind, const char *what)
{
    jobj s = j2c_string_utf8(t, what);
    if (t->exc) return;
    if (kind == 1) throw(t, j2c_new_NoSuchMethodError(t, s));
    else if (kind == 2) throw(t, j2c_new_NoSuchFieldError(t, s));
    else throw(t, j2c_new_NoClassDefFoundError(t, s));
}

jobj j2c_string(J2cThread *t, const jchar *units, int len)
{
    jobj chars = j2c_newarray(t, &j2c_prim_C, len);
    jobj s;
    if (!chars) return 0;
    memcpy(J2C_ADATA(chars), units, len * sizeof(jchar));
    s = j2c_new(t, &K_java_lang_String);
    if (!s) return 0;
    ((S_java_lang_String *)s)->f_value = chars;
    ((S_java_lang_String *)s)->f_count = len;
    return s;
}

jobj j2c_string_utf8(J2cThread *t, const char *p)
{
    size_t n = strlen(p), k = 0;
    jchar *u = malloc((n + 1) * sizeof(jchar));
    jobj s;
    const unsigned char *q = (const unsigned char *)p;
    while (*q) {
        unsigned c = *q++;
        if (c >= 0xe0 && q[0] && q[1]) {
            c = ((c & 0x0f) << 12) | ((q[0] & 0x3f) << 6) | (q[1] & 0x3f);
            q += 2;
        } else if (c >= 0xc0 && q[0]) {
            c = ((c & 0x1f) << 6) | (q[0] & 0x3f);
            q++;
        }
        u[k++] = (jchar)c;
    }
    s = j2c_string(t, u, (int)k);
    free(u);
    return s;
}

static jobj *intern_tab;
static unsigned intern_cap, intern_n;

static unsigned str_hash(const jchar *u, int n)
{
    unsigned h = 0;
    int i;
    for (i = 0; i < n; i++) h = h * 31 + u[i];
    return h;
}

static const jchar *str_units(jobj s, int *n)
{
    S_java_lang_String *x = (S_java_lang_String *)s;
    *n = x->f_count;
    return (const jchar *)J2C_ADATA(x->f_value) + x->f_offset;
}

static pthread_mutex_t intern_lock = PTHREAD_MUTEX_INITIALIZER;

static void intern_grow(void)
{
    unsigned oc = intern_cap, j, i;
    jobj *old = intern_tab;
    intern_cap = oc ? oc * 2 : 1024;
    intern_tab = calloc(intern_cap, sizeof(jobj));
    intern_n = 0;
    for (j = 0; j < oc; j++)
        if (old[j]) {
            int m;
            const jchar *v = str_units(old[j], &m);
            for (i = str_hash(v, m) & (intern_cap - 1); intern_tab[i]; i = (i + 1) & (intern_cap - 1)) ;
            intern_tab[i] = old[j];
            intern_n++;
        }
    free(old);
}

static jobj intern_find(const jchar *u, int n, jobj add)
{
    unsigned i;
    if (intern_n * 2 >= intern_cap) intern_grow();
    for (i = str_hash(u, n) & (intern_cap - 1); intern_tab[i]; i = (i + 1) & (intern_cap - 1)) {
        int m;
        const jchar *v = str_units(intern_tab[i], &m);
        if (m == n && !memcmp(u, v, n * sizeof(jchar))) return intern_tab[i];
    }
    if (add) {
        intern_tab[i] = add;
        intern_n++;
    }
    return add;
}

jobj j2c_intern_units(J2cThread *t, const jchar *u, int n, jobj existing)
{
    jobj r;
    pthread_mutex_lock(&intern_lock);
    r = intern_find(u, n, 0);
    pthread_mutex_unlock(&intern_lock);
    if (r) return r;
    if (!existing) existing = j2c_string(t, u, n);
    if (!existing) return 0;
    pthread_mutex_lock(&intern_lock);
    r = intern_find(u, n, existing);
    pthread_mutex_unlock(&intern_lock);
    return r;
}

void j2c_rt_roots(void (*mark)(void *))
{
    unsigned i;
    J2cClass *a;
    J2cClass *prims[] = { &j2c_prim_Z, &j2c_prim_B, &j2c_prim_C, &j2c_prim_S, &j2c_prim_I, &j2c_prim_J,
                          &j2c_prim_F, &j2c_prim_D, &j2c_prim_V };
    for (i = 0; i < intern_cap; i++)
        if (intern_tab[i]) mark(intern_tab[i]);
    for (a = aclasses; a; a = (J2cClass *)a->init_thread)
        if (a->classobj) mark(a->classobj);
    for (i = 0; i < 9; i++)
        if (prims[i]->classobj) mark(prims[i]->classobj);
}

jobj j2c_intern(J2cThread *t, jobj s)
{
    int n;
    const jchar *u = str_units(s, &n);
    return j2c_intern_units(t, u, n, s);
}

jobj j2c_make_lit(J2cThread *t, int n)
{
    const J2cLitDesc *d = &j2c_lit_desc[n];
    jobj s;
    if (d->len < 0) {
        const unsigned char *b = d->units;
        int i, len = -d->len;
        jchar *u = malloc((len ? len : 1) * sizeof *u);
        if (!u) j2c_fatal("literal");
        for (i = 0; i < len; i++) u[i] = b[i];
        s = j2c_intern_units(t, u, len, 0);
        free(u);
    } else {
        s = j2c_intern_units(t, d->units, d->len, 0);
    }
    j2c_lits[n] = s;
    return s;
}

J2cThread *j2c_main_thread;

static void uncaught(J2cThread *t)
{
    jobj e = t->exc;
    t->exc = 0;
    if (t->jthread) {
        t->keep[1] = e;
        j2c_call_thread_uncaught(t, t->jthread, e);
        t->keep[1] = 0;
        if (!t->exc) return;
        e = t->exc;
        t->exc = 0;
    }
    fprintf(stderr, "j2c: uncaught %s\n", e->cls->name);
}

void j2c_thread_run(J2cThread *t)
{
    j2c_call_thread_run(t, t->jthread);
    if (t->exc) uncaught(t);
    j2c_call_thread_cleanup(t, t->jthread);
    t->exc = 0;
}

static void boot_thread(J2cThread *t)
{
    jobj g, th;
    j2c_init_class(t, &K_java_lang_ThreadGroup);
    if (t->exc) return;
    g = j2c_new(t, &K_java_lang_ThreadGroup);
    if (!g) return;
    t->keep[0] = g;
    j2c_call_threadgroup_init(t, g);
    if (t->exc) return;
    j2c_init_class(t, &K_java_lang_Thread);
    if (t->exc) return;
    G_java_lang_Thread__systemThreadGroup = g;
    th = j2c_new(t, &K_java_lang_Thread);
    if (!th) return;
    t->jthread = th;
    ((S_java_lang_Thread *)th)->f_threadRef = (jlong)(intptr_t)t;
    ((S_java_lang_Thread *)th)->f_started = 1;
    j2c_call_thread_init(t, th, 0, 0, 5, 0);
    t->keep[0] = 0;
}

int main(int argc, char **argv)
{
    J2cThread *t;
    jobj args;
    const char *lim = getenv("J2C_HEAP_MB");
    int i, first, rc = 0;
    char top;
    first = j2c_parse_args(argc, argv);
    j2c_heap_init(lim ? (size_t)atoi(lim) << 20 : j2c_xmx ? j2c_xmx / 4 * 5 : (size_t)20 << 20);
    t = j2c_thread_main(&top);
    j2c_main_thread = t;
    j2c_init_class(t, &K_java_lang_String);
    if (!t->exc) {
        jobj e = j2c_new_OutOfMemoryError(t);
        if (e) j2c_gc_set_oome(e);
    }
    if (!t->exc) boot_thread(t);
    if (!t->exc) j2c_refs_start(t);
    if (!t->exc) j2c_init_class(t, &K_java_lang_System);
    if (t->exc) {
        uncaught(t);
        return 1;
    }
    args = j2c_newarray(t, &K_java_lang_String, argc - first);
    t->keep[2] = args;
    for (i = first; i < argc && !t->exc; i++) {
        jobj s = j2c_string_utf8(t, argv[i]);
        if (s) ((jobj *)J2C_ADATA(args))[i - first] = s;
    }
    if (!t->exc) j2c_main(t, args);
    t->keep[2] = 0;
    if (t->exc) {
        uncaught(t);
        rc = 1;
    }
    j2c_call_thread_cleanup(t, t->jthread);
    t->exc = 0;
    j2c_wait_nondaemon(t);
    return rc;
}
