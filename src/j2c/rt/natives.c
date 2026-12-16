#include "gen.h"
#include <errno.h>
#include <fcntl.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <unistd.h>

jobj j2c_intern(J2cThread *t, jobj s);

#define STR(o) ((S_java_lang_String *)(o))
#define STR_CHARS(o) ((jchar *)J2C_ADATA(STR(o)->f_value) + STR(o)->f_offset)
#define VMCLASS(o) (((S_java_lang_Class *)(o))->vmclass)

static void throw_obj(J2cThread *t, jobj e)
{
    if (e) t->exc = e;
}

static char *cstring(jobj bytes)
{
    jint n = J2C_ALEN(bytes);
    char *s = malloc(n + 1);
    memcpy(s, J2C_ADATA(bytes), n);
    s[n] = 0;
    if (n && s[n - 1] == 0) n--;
    return s;
}

static uint32_t hash_seed = 0x2545F491u;

jint M_java_lang_Object__hashCode___4I(J2cThread *t, jobj o)
{
    (void)t;
    while (!o->hash) {
        hash_seed ^= hash_seed << 13;
        hash_seed ^= hash_seed >> 17;
        hash_seed ^= hash_seed << 5;
        o->hash = hash_seed & 0x7fffffff;
    }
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
    r = malloc(size);
    if (!r) {
        throw_obj(t, j2c_new_OutOfMemoryError(t));
        return 0;
    }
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

static const char *const props[] = {
    "java.vendor", "IBM Corporation",
    "java.vm.name", "j2c",
    "os.name", "QNX",
    "os.arch", "sh",
    "file.separator", "/",
    "path.separator", ":",
    "line.separator", "\n",
    "user.dir", "/",
    "java.home", "/j9",
    0
};

jobj M_java_lang_System__getPropertyList___4_3Ljava_lang_String_2(J2cThread *t)
{
    int n = 0, i;
    jobj a;
    while (props[n]) n++;
    a = j2c_newarray(t, &K_java_lang_String, n);
    if (!a) return 0;
    for (i = 0; i < n; i++) {
        jobj s = j2c_string_utf8(t, props[i]);
        if (!s) return 0;
        J2C_AELEM(a, jobj, i) = s;
    }
    return a;
}

jobj M_java_lang_Throwable__fillInStackTrace___4Ljava_lang_Throwable_2(J2cThread *t, jobj e)
{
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
    J2cClass **c;
    jint n = STR(name)->f_count, i;
    const jchar *u = STR_CHARS(name);
    (void)loader;
    for (c = j2c_all_classes; *c; c++) {
        const char *cn = (*c)->name;
        for (i = 0; i < n && cn[i] && cn[i] == u[i]; i++) ;
        if (i == n && !cn[i]) {
            if (init) {
                j2c_init_class(t, *c);
                if (t->exc) return 0;
            }
            return j2c_class_object(t, *c);
        }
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

jobj M_java_lang_Class__getClassLoaderImpl___4Ljava_lang_ClassLoader_2(J2cThread *t, jobj c)
{
    (void)t;
    (void)c;
    return 0;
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

jobj M_java_lang_ClassLoader__getStackClassLoader__I_4Ljava_lang_ClassLoader_2(J2cThread *t, jint depth)
{
    (void)t;
    (void)depth;
    return 0;
}

jobj M_com_ibm_oti_vm_VM__getStackClassLoader__I_4Ljava_lang_ClassLoader_2(J2cThread *t, jint depth)
{
    (void)t;
    (void)depth;
    return 0;
}

jint M_com_ibm_oti_vm_VM__isBootstrapClassLoader__Ljava_lang_ClassLoader_2_4Z(J2cThread *t, jobj l)
{
    (void)t;
    return l == 0;
}

jint M_com_ibm_oti_vm_VM__useNativesImpl___4Z(J2cThread *t)
{
    (void)t;
    return 0;
}

void M_com_ibm_oti_vm_VM__dumpString__Ljava_lang_String_2_4V(J2cThread *t, jobj s)
{
    jint n, i;
    (void)t;
    if (!s) return;
    n = STR(s)->f_count;
    for (i = 0; i < n; i++) fputc(STR_CHARS(s)[i] & 0xff, stdout);
    fflush(stdout);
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

void M_java_io_File__oneTimeInitialization___4V(J2cThread *t) { (void)t; }
void M_java_io_FileDescriptor__oneTimeInitialization___4V(J2cThread *t) { (void)t; }
void M_java_io_FileInputStream__oneTimeInitialization___4V(J2cThread *t) { (void)t; }
void M_java_io_FileOutputStream__oneTimeInitialization___4V(J2cThread *t) { (void)t; }
void M_java_security_AccessController__initializeInternal___4V(J2cThread *t) { (void)t; }
void M_java_lang_ref_Reference__initReferenceImpl__Ljava_lang_Object_2_4V(J2cThread *t, jobj r, jobj o)
{
    (void)t;
    (void)r;
    (void)o;
}

jint M_java_io_File__isCaseSensitiveImpl___4Z(J2cThread *t)
{
    (void)t;
    return 1;
}

jint M_java_io_File__existsImpl___3B_4Z(J2cThread *t, jobj f, jobj path)
{
    struct stat st;
    char *p = cstring(path);
    int r = stat(p, &st) == 0;
    (void)t;
    (void)f;
    free(p);
    return r;
}

jint M_java_io_File__isAbsoluteImpl___3B_4Z(J2cThread *t, jobj f, jobj path)
{
    (void)t;
    (void)f;
    return J2C_ALEN(path) > 0 && J2C_AELEM(path, jbyte, 0) == '/';
}

jobj M_java_io_File__properPathImpl___3B_4_3B(J2cThread *t, jobj path)
{
    char cwd[4096];
    jint n = J2C_ALEN(path), m;
    jobj r;
    if (n > 0 && J2C_AELEM(path, jbyte, 0) == '/') return path;
    if (!getcwd(cwd, sizeof cwd)) strcpy(cwd, "/");
    m = (jint)strlen(cwd);
    r = j2c_newarray(t, &j2c_prim_B, m + 1 + n);
    if (!r) return 0;
    memcpy(J2C_ADATA(r), cwd, m);
    J2C_AELEM(r, jbyte, m) = '/';
    memcpy((char *)J2C_ADATA(r) + m + 1, J2C_ADATA(path), n);
    return r;
}

void M_java_io_FileOutputStream__writeImpl___3BIIJ_4V(J2cThread *t, jobj s, jobj buf, jint off, jint len, jlong fd)
{
    const char *p;
    (void)s;
    if (!buf) {
        j2c_throw_npe(t);
        return;
    }
    if (off < 0 || len < 0 || off > J2C_ALEN(buf) - len) {
        throw_obj(t, j2c_new_ArrayIndexOutOfBoundsException(t, 0));
        return;
    }
    p = (const char *)J2C_ADATA(buf) + off;
    while (len > 0) {
        ssize_t w = write((int)fd, p, len);
        if (w < 0) {
            if (errno == EINTR) continue;
            return;
        }
        p += w;
        len -= (jint)w;
    }
}

jint M_java_io_FileInputStream__openImpl___3B_4I(J2cThread *t, jobj s, jobj path)
{
    char *p = cstring(path);
    int fd = open(p, O_RDONLY);
    (void)t;
    free(p);
    if (fd < 0) return -1;
#ifdef J2C_HAS_java_io_FileInputStream
    ((S_java_io_FileDescriptor *)((S_java_io_FileInputStream *)s)->f_fd)->f_descriptor = fd;
#endif
    return 0;
}

jint M_java_io_FileInputStream__readImpl___3BIIJ_4I(J2cThread *t, jobj s, jobj buf, jint off, jint len, jlong fd)
{
    ssize_t r;
    (void)s;
    if (!buf) {
        j2c_throw_npe(t);
        return 0;
    }
    if (off < 0 || len < 0 || off > J2C_ALEN(buf) - len) {
        throw_obj(t, j2c_new_ArrayIndexOutOfBoundsException(t, 0));
        return 0;
    }
    if (len == 0) return 0;
    do r = read((int)fd, (char *)J2C_ADATA(buf) + off, len); while (r < 0 && errno == EINTR);
    return r <= 0 ? -1 : (jint)r;
}

jint M_java_io_FileInputStream__available___4I(J2cThread *t, jobj s)
{
    (void)t;
    (void)s;
    return 0;
}

void M_java_io_FileInputStream__closeImpl___4V(J2cThread *t, jobj s)
{
    (void)t;
#ifdef J2C_HAS_java_io_FileInputStream
    {
        S_java_io_FileDescriptor *fd = (S_java_io_FileDescriptor *)((S_java_io_FileInputStream *)s)->f_fd;
        if (fd && fd->f_descriptor > 2) close((int)fd->f_descriptor);
        if (fd) fd->f_descriptor = -1;
    }
#endif
}

void M_java_util_Arrays__fillImpl___3CIIC_4V(J2cThread *t, jobj a, jint from, jint to, jint v)
{
    jint i;
    (void)t;
    for (i = from; i < to; i++) J2C_AELEM(a, jchar, i) = (jchar)v;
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
