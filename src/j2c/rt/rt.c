#include "gen.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern J2cClass *j2c_all_classes[];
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
    (void)t;
    fprintf(stderr, "j2c: native not implemented: %s\n", what);
    exit(71);
}

jfloat j2c_frem(jfloat a, jfloat b) { return fmodf(a, b); }
jdouble j2c_drem(jdouble a, jdouble b) { return fmod(a, b); }

static void throw(J2cThread *t, jobj e)
{
    if (e) t->exc = e;
}

static size_t heap_used, heap_limit;

static void *j2c_alloc(J2cThread *t, size_t n)
{
    void *p;
    if (heap_used + n > heap_limit) {
        fprintf(stderr, "j2c: heap limit of %lu bytes reached\n", (unsigned long)heap_limit);
        exit(3);
    }
    p = calloc(1, n);
    if (p) heap_used += n;
    if (!p) {
        jobj e = j2c_new_OutOfMemoryError(t);
        if (e) t->exc = e;
    }
    return p;
}

jobj j2c_new(J2cThread *t, J2cClass *c)
{
    J2cObject *o = j2c_alloc(t, c->size);
    if (o) o->cls = c;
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

J2cClass *j2c_array_class(J2cClass *elem)
{
    static J2cClass *ifaces[2];
    J2cClass *a;
    char buf[512];
    if (elem->arrayclass) return elem->arrayclass;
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
    a->vtable = K_java_lang_Object.vtable;
    a->elem = elem;
    a->esize = (elem->flags & J2C_PRIMITIVE) ? elem->esize : (int)sizeof(jobj);
    a->init_state = 2;
    elem->arrayclass = a;
    return a;
}

static J2cClass *class_by_name(const char *dotted)
{
    J2cClass **c;
    for (c = j2c_all_classes; *c; c++)
        if (!strcmp((*c)->name, dotted)) return *c;
    return 0;
}

static J2cClass *class_by_desc(const char *d, int len)
{
    char buf[512];
    int i;
    if (d[0] == '[') {
        J2cClass *e = class_by_desc(d + 1, len - 1);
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
    J2cClass *c = class_by_desc(d, strlen(d));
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

void j2c_aastore(J2cThread *t, jobj a, jint i, jobj v)
{
    if (v && !j2c_subclass(v->cls, a->cls->elem)) {
        jobj e = j2c_new_ArrayStoreException(t);
        if (e) t->exc = e;
        return;
    }
    J2C_AELEM(a, jobj, i) = v;
}

void j2c_init_class(J2cThread *t, J2cClass *c)
{
    if (c->init_state == 2 || c->init_state == 1) return;
    if (c->init_state == 3) {
        throw(t, j2c_new_NoClassDefFoundError(t, j2c_string_utf8(t, c->name)));
        return;
    }
    c->init_state = 1;
    if (c->super && !(c->flags & J2C_INTERFACE)) {
        j2c_init_class(t, c->super);
        if (t->exc) {
            c->init_state = 3;
            return;
        }
    }
    if (c->init) c->init(t);
    if (t->exc) {
        jobj e = t->exc;
        c->init_state = 3;
        if (!j2c_subclass(e->cls, &K_java_lang_Error)) {
            jobj w;
            t->exc = 0;
            w = j2c_new_ExceptionInInitializerError(t, e);
            if (w) t->exc = w;
        }
        return;
    }
    c->init_state = 2;
}

jobj j2c_class_object(J2cThread *t, J2cClass *c)
{
    if (!c->classobj) {
        jobj o = j2c_new(t, &K_java_lang_Class);
        if (!o) return 0;
        ((S_java_lang_Class *)o)->vmclass = c;
        c->classobj = o;
    }
    return c->classobj;
}

void j2c_monitor_enter(J2cThread *t, jobj o) { (void)t; o->lock++; }
void j2c_monitor_exit(J2cThread *t, jobj o) { (void)t; o->lock--; }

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

jobj j2c_intern_units(J2cThread *t, const jchar *u, int n, jobj existing)
{
    unsigned h, i;
    if (intern_n * 2 >= intern_cap) {
        unsigned oc = intern_cap, j;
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
    h = str_hash(u, n);
    for (i = h & (intern_cap - 1); intern_tab[i]; i = (i + 1) & (intern_cap - 1)) {
        int m;
        const jchar *v = str_units(intern_tab[i], &m);
        if (m == n && !memcmp(u, v, n * sizeof(jchar))) return intern_tab[i];
    }
    if (!existing) existing = j2c_string(t, u, n);
    if (!existing) return 0;
    intern_tab[i] = existing;
    intern_n++;
    return existing;
}

jobj j2c_intern(J2cThread *t, jobj s)
{
    int n;
    const jchar *u = str_units(s, &n);
    return j2c_intern_units(t, u, n, s);
}

jobj j2c_make_lit(J2cThread *t, int n)
{
    jobj s = j2c_intern_units(t, j2c_lit_desc[n].units, j2c_lit_desc[n].len, 0);
    j2c_lits[n] = s;
    return s;
}

static void uncaught(J2cThread *t)
{
    jobj e = t->exc, s;
    t->exc = 0;
    s = j2c_throwable_tostring(t, e);
    fprintf(stderr, "Exception in thread \"main\" ");
    if (s && !t->exc) {
        int n, i;
        const jchar *u = str_units(s, &n);
        for (i = 0; i < n; i++) fputc(u[i] < 128 ? u[i] : '?', stderr);
    } else {
        fprintf(stderr, "%s", e->cls->name);
    }
    fputc('\n', stderr);
}

J2cThread *j2c_main_thread;

int main(int argc, char **argv)
{
    static J2cThread th;
    J2cThread *t = &th;
    jobj args;
    const char *lim = getenv("J2C_HEAP_MB");
    int i;
    heap_limit = (size_t)(lim ? atoi(lim) : 16) << 20;
    j2c_main_thread = t;
    j2c_init_class(t, &K_java_lang_String);
    if (!t->exc) j2c_init_class(t, &K_java_lang_System);
    if (t->exc) {
        uncaught(t);
        return 1;
    }
    args = j2c_newarray(t, &K_java_lang_String, argc - 1);
    for (i = 1; i < argc && !t->exc; i++) ((jobj *)J2C_ADATA(args))[i - 1] = j2c_string_utf8(t, argv[i]);
    if (!t->exc) j2c_main(t, args);
    if (getenv("J2C_STATS")) fprintf(stderr, "j2c heap used %lu bytes\n", (unsigned long)heap_used);
    if (t->exc) {
        uncaught(t);
        return 1;
    }
    return 0;
}
