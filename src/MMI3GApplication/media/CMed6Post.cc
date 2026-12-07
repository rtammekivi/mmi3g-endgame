/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct M08f63248 {
    char m_0[4];
    int m_v;
};

struct Q08f63248 {
    int f(M08f63248 *m, int a, int b) __asm__("FUN_08f63248");
    int test(int a) __asm__("FUN_0806ee98");
    void ok(M08f63248 *m) __asm__("FUN_08f631f8");
    void fail(M08f63248 *m, int b, int a) __asm__("FUN_0806f254");
};

int Q08f63248::f(M08f63248 *m, int a, int b)
{
    int r = 0;
    if (test(a)) {
        m->m_v = b;
        ok(m);
    } else {
        fail(m, b, a);
        r = 1;
    }
    return r;
}

struct M08f68a80 {
    char m_0[4];
    int m_v;
};

struct Q08f68a80 {
    int f(M08f68a80 *m, int a, int b) __asm__("FUN_08f68a80");
    int test(int a) __asm__("FUN_0806ee98");
    void ok(M08f68a80 *m) __asm__("FUN_08f68a2c");
    void fail(M08f68a80 *m, int b, int a) __asm__("FUN_0806f254");
};

int Q08f68a80::f(M08f68a80 *m, int a, int b)
{
    int r = 0;
    if (test(a)) {
        m->m_v = b;
        ok(m);
    } else {
        fail(m, b, a);
        r = 1;
    }
    return r;
}

