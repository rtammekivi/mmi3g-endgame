/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN5Ld09cC1ERKS_=0x080bbb08 _ZN5Ld09cD1Ev=0x0804d504 _ZN5Laad8C1Ev=0x08073e7c _ZN5Laad8D1Ev=0x0804d504 */
#include "CHBTrace.h"

extern const CHBTraceInfo ti089bd09c __asm__("d_09d08aac");
extern const char s089bd09c_1[] __asm__("s_0971b244");
extern const char s089bd09c_2[] __asm__("s_0971a4e0");

struct Ld09c {
    int count;
    int d[3];
    Ld09c(const Ld09c &);
    ~Ld09c();
    int &operator[](int i) __asm__("FUN_0806baf8");
    void remove(int a, int b) __asm__("FUN_080dda68");
};
struct Sd09c {
    char *p;
};
struct Arr09c {
    int count;
    int d[3];
    void *at(int j) __asm__("FUN_080643b4");
    void add(Sd09c *s) __asm__("FUN_08064d54");
};
struct C089bd09c {
    char pad0[0x104];
    char m_104[0x18];
    Arr09c m_11c[16];
    void f(const Ld09c &src, Sd09c *s) __asm__("FUN_089bd09c");
};

extern void *fn0902de64(const char *, void *) __asm__("FUN_0902de64");
extern int fn0806d7e8(void *, Sd09c *) __asm__("FUN_0806d7e8");
extern void fn0902e14c(void *, Ld09c *, const int &) __asm__("FUN_0902e14c");
extern void fn0902de94(void *, void *) __asm__("FUN_0902de94");

void C089bd09c::f(const Ld09c &src, Sd09c *s)
{
    CHBTrace t(&ti089bd09c);
    Ld09c list(src);
    void *h = fn0902de64(s->p + 17, m_104);
    if (!h) {
        t.error(s089bd09c_1, s->p + 17);
        t.error(s089bd09c_2);
    } else {
        for (int i = 0; i < list.count; i++) {
            int j;
            bool found = false;
            for (j = 0; j < m_11c[list[i]].count; j++) {
                if (fn0806d7e8(m_11c[list[i]].at(j), s)) {
                    list.remove(i, i);
                    i--;
                    found = true;
                    break;
                }
            }
            if (!found)
                m_11c[list[i]].add(s);
        }
        fn0902e14c(h, &list, 1);
        fn0902de94(h, m_104);
    }
}

extern const CHBTraceInfo ti089baad8 __asm__("d_09d08a34");
extern const char s089baad8_1[] __asm__("s_0971a494");
extern const char s089baad8_2[] __asm__("s_0971a4e0");

struct Laad8 {
    int count;
    int d[3];
    Laad8();
    ~Laad8();
    void resize(int n, const int &v) __asm__("FUN_0814b1e0");
    void append(const unsigned &v) __asm__("FUN_0806bec8");
};
struct Saad8 {
    char *p;
};
struct Arraad8 {
    int count;
    int d[3];
    Saad8 *at(int j) __asm__("FUN_080643b4");
};
struct C089baad8 {
    char pad0[0x104];
    char m_104[0x18];
    Arraad8 m_11c[0x117];
    void f(const int &key, const int &val) __asm__("FUN_089baad8");
};

extern void fn0902e14c_b(void *, Laad8 *, const int &) __asm__("FUN_0902e14c");

void C089baad8::f(const int &key, const int &val)
{
    CHBTrace t(&ti089baad8);
    Laad8 list;
    for (int i = 0; i <= 0x116; i++) {
        if (i == key || key == 0x118) {
            list.resize(0, 0);
            list.append(i);
            for (int j = 0; j < m_11c[i].count; j++) {
                void *h = fn0902de64(m_11c[i].at(j)->p + 17, m_104);
                if (!h) {
                    t.error(s089baad8_1, m_11c[i].at(j)->p + 17);
                    t.error(s089baad8_2);
                } else {
                    fn0902e14c_b(h, &list, val);
                    fn0902de94(h, m_104);
                }
            }
        }
    }
}

extern const CHBTraceInfo ti08426bf0 __asm__("d_09cdb948");
extern const char s08426bf0_1[] __asm__("s_095101c8");
extern const char s08426bf0_2[] __asm__("s_095101fc");
extern const char s08426bf0_3[] __asm__("s_0951024c");
extern const char s08426bf0_4[] __asm__("s_095102b8");

struct E6bf0_3 {
    unsigned char a;
    unsigned char b;
    unsigned char c;
};
struct E6bf0_12 {
    unsigned char a;
    unsigned char b;
    unsigned char pad[10];
};

extern const unsigned char g095d00a8 __asm__("d_095d00a8");
extern const unsigned char g095d00a0 __asm__("d_095d00a0");
extern const int g095d00b0 __asm__("d_095d00b0");
extern const E6bf0_3 g095d0070[] __asm__("d_095d0070");
extern E6bf0_12 g09cf5a5c[] __asm__("d_09cf5a5c");

bool f08426bf0(void *) __asm__("FUN_08426bf0");
bool f08426bf0(void *)
{
    CHBTrace t(&ti08426bf0);
    bool ok = true;
    t.info(s08426bf0_1);
    if (g095d00a8 == 0 || g095d00a0 == 0) {
        ok = false;
        t.error(s08426bf0_2, g095d00a8, g095d00a0);
    }
    if (ok) {
        for (unsigned char i = 0; i < g095d00a0 && ok; i++) {
            bool foundA = false;
            if (!g095d00b0) {
                for (unsigned char j = 0; j < g095d00a8 && ok && !foundA; j++) {
                    if (g095d0070[i].a == g09cf5a5c[j].a)
                        foundA = true;
                }
            } else {
                foundA = true;
            }
            bool foundB = false;
            for (unsigned char j = 0; j < g095d00a8 && ok && !foundB; j++) {
                if (g095d0070[i].b == g09cf5a5c[j].b)
                    foundB = true;
            }
            if (!foundA) {
                t.error(s08426bf0_3, g095d0070[i].a, i);
                ok = false;
            }
            if (!foundB) {
                t.error(s08426bf0_4, g095d0070[i].b, i);
                ok = false;
            }
        }
    }
    return ok;
}
