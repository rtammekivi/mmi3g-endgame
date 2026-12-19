/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo trace __asm__("d_09d83528");
extern const char s8084[] __asm__("s_099e8084");
extern const char s80d4[] __asm__("s_099e80d4");
int rel(int *x) __asm__("FUN_0804ad68");
class S {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual int put(int *x, int b);
};
int send(S *self, int *x, int b, const char *tag, int *o) __asm__("FUN_09229a34");
int send(S *self, int *x, int b, const char *tag, int *o)
{
    CHBTrace t(&trace);
    int ok = 1;
    if (!self->put(x, b)) {
        t.warning(s8084, tag);
        ok = 0;
    } else if (((o != 0) & (x != 0)) != 0)
        *o = x[2];
    if (rel(x))
        t.warning(s80d4, tag);
    return ok;
}

struct Q;
struct Pair { int key; int value; };
int find(void *self, int **x, const char *tag, Q *q, int n) __asm__("FUN_09229914");
int send(void *self, int *x, int b, const char *tag, void *p) __asm__("FUN_09229a34");
int query(void *a, int b, const char *tag, Q *q, int n) __asm__("FUN_09229adc");
int query(void *a, int b, const char *tag, Q *q, int n)
{
    int *x;
    if (find(a, &x, tag, q, n) == 1)
        return send(a, x, b, tag, 0);
    return 0;
}
int h(int v, const Pair *t, int n) __asm__("FUN_092294ec");
int h(int v, const Pair *t, int n)
{
    if (t)
        for (int i = 0; i < n; i++)
            if (t[i].key == v)
                return t[i].value;
    return 0;
}
extern const char s7f94[] __asm__("s_099e7f94");
extern const char s7fe0[] __asm__("s_099e7fe0");
extern const char s8040[] __asm__("s_099e8040");
struct Q {
    const char *name;
    int kind;
    int value;
    int ptr;
};
int *open(void *self, const char *tag) __asm__("FUN_089eb664");
int set1(int *x, const char *name, int v) __asm__("FUN_0804ac34");
int set2(int *x, const char *name, int v) __asm__("FUN_08048c60");
int set3(int *x, const char *name, int v) __asm__("FUN_08049964");
int find(void *self, int **x, const char *tag, Q *q, unsigned n) __asm__("FUN_09229914");
int find(void *self, int **x, const char *tag, Q *q, unsigned n)
{
    CHBTrace t(&trace);
    int err = 0;
    *x = open(self, tag);
    if (!*x) {
        t.warning(s7f94, tag);
        return 0;
    }
    for (unsigned i = 0; i < n; i++) {
        switch (q[i].kind) {
        case 1:
            err = set1(*x, q[i].name, q[i].value);
            break;
        case 2:
            err = set2(*x, q[i].name, q[i].value);
            break;
        case 3:
            err = set3(*x, q[i].name, q[i].ptr);
            break;
        default:
            t.warning(s8040, q[i].kind);
            err = 2;
            break;
        }
        if (err) {
            t.warning(s7fe0, q[i].name, tag, err);
            break;
        }
    }
    return err == 0;
}
extern const char s7efc[] __asm__("s_099e7efc");
extern const char s7f3c[] __asm__("s_099e7f3c");
struct E {
    int value;
    const char *name;
};
int get1(void *m, const char *name, int *v) __asm__("FUN_0804beb0");
int get2(void *m, const char *name, int *v) __asm__("FUN_0804b874");
int get3(void *m, const char *name, int **v) __asm__("FUN_0804cd3c");
int cmp(const char *a, const char *b) __asm__("FUN_0804bcd4");
int parse(void *m, Q *q, unsigned n) __asm__("FUN_09229828");
int parse(void *m, Q *q, unsigned n)
{
    CHBTrace t(&trace);
    int ok = 1;
    for (unsigned i = 0; i < n; i++) {
        int r;
        switch (q[i].kind) {
        case 1:
            q[i].value = 0;
            r = get1(m, q[i].name, &q[i].value);
            break;
        case 2:
            q[i].value = 0;
            r = get2(m, q[i].name, &q[i].value);
            break;
        case 3: {
            int *p = 0;
            r = get3(m, q[i].name, &p);
            if (p)
                q[i].ptr = *p;
            break;
        }
        default:
            t.warning(s7efc, q[i].kind);
            r = 2;
            break;
        }
        if (r) {
            t.warning(s7f3c, q[i].name, r);
            ok = 0;
        }
    }
    return ok;
}
int lookup(const char *s, int def, const E *t, int n, int *found) __asm__("FUN_0922951c");
int lookup(const char *s, int def, const E *t, int n, int *found)
{
    if (((t != 0) & (s != 0)) != 0) {
        for (int i = 0; i < n; i++) {
            if (!cmp(t[i].name, s)) {
                if (found)
                    *found = 1;
                return t[i].value;
            }
        }
    }
    if (found)
        *found = 0;
    return def;
}
