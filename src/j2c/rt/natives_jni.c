#include "gen.h"
#include "rt.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STR(o) ((S_java_lang_String *)(o))
#define STR_CHARS(o) ((jchar *)J2C_ADATA(STR(o)->f_value) + STR(o)->f_offset)
#define ENV_THREAD(env) ((J2cThread *)((char *)(env) - offsetof(J2cThread, jni)))

int j2c_jni_open(const char *path);

int j2c_jni_alen(void *a) { return J2C_ALEN((jobj)a); }
void *j2c_jni_adata(void *a) { return J2C_ADATA((jobj)a); }
int j2c_jni_slen(void *s) { return STR((jobj)s)->f_count; }
const jchar *j2c_jni_schars(void *s) { return STR_CHARS((jobj)s); }

static jobj local_ref(J2cThread *t, jobj r)
{
    if (!r) return 0;
    if (t->njlocal == t->capjlocal) {
        int cap = t->capjlocal ? t->capjlocal * 2 : 16;
        jobj *p = realloc(t->jlocal, cap * sizeof *p);
        if (!p) return r;
        t->jlocal = p;
        t->capjlocal = cap;
    }
    t->jlocal[t->njlocal++] = r;
    return r;
}

void *j2c_jni_string(void *env, const jchar *u, int n)
{
    J2cThread *t = ENV_THREAD(env);
    void *r;
    j2c_leave_native(t);
    r = local_ref(t, j2c_string(t, u, n));
    j2c_enter_native(t);
    return r;
}

void *j2c_jni_class(void *env, void *o)
{
    J2cThread *t = ENV_THREAD(env);
    void *r;
    j2c_leave_native(t);
    r = local_ref(t, j2c_class_object(t, ((jobj)o)->cls));
    j2c_enter_native(t);
    return r;
}

void *j2c_jni_exc(void *env, int clear)
{
    J2cThread *t = ENV_THREAD(env);
    jobj e = t->exc;
    if (clear) t->exc = 0;
    return e;
}

void j2c_throw_unsatisfied(J2cThread *t, const char *what)
{
    jobj s = j2c_string_utf8(t, what), e;
    if (t->exc) return;
    e = j2c_new_UnsatisfiedLinkError(t, s);
    if (e) t->exc = e;
}

static char *cbytes(jobj b)
{
    jint n = J2C_ALEN(b);
    char *s = malloc(n + 1);
    memcpy(s, J2C_ADATA(b), n);
    s[n] = 0;
    return s;
}

jobj M_java_lang_ClassLoader__loadLibraryWithPath___3BLjava_lang_ClassLoader_2_3B_4_3B(J2cThread *t, jobj name,
                                                                                         jobj loader, jobj path)
{
    char *n = cbytes(name), *p = path ? cbytes(path) : 0, buf[1024];
    const char *msg = "library not found";
    int ok = 0;
    jobj r;
    (void)loader;
    j2c_enter_native(t);
    if (strchr(n, '/')) ok = j2c_jni_open(n);
    else if (p) {
        char *s = p, *e;
        for (; !ok && s; s = e ? e + 1 : 0) {
            e = strchr(s, ':');
            if (e) *e = 0;
            snprintf(buf, sizeof buf, "%s/lib%s.so", *s ? s : ".", n);
            ok = j2c_jni_open(buf);
        }
    } else {
        snprintf(buf, sizeof buf, "lib%s.so", n);
        ok = j2c_jni_open(buf);
    }
    j2c_leave_native(t);
    if (!ok && getenv("J2C_JNI_FAKE")) ok = 1;
    free(n);
    free(p);
    if (ok) return 0;
    r = j2c_newarray(t, &j2c_prim_B, (jint)strlen(msg));
    if (r) memcpy(J2C_ADATA(r), msg, strlen(msg));
    return r;
}
