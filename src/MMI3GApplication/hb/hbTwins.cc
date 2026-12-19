/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 _ZN9B08e2c780C2Ev=0x0937483c _ZN9V08e2c780C1Ev=0x08e2c780 _ZTV9V08e2c780=0x09866cf8 _ZN9S09361638C1ERK9T09361638RKi=0x09361638 _ZN9S0936167caSERKS_=0x0936167c _ZN7CHBListI9D0931b9e0ED1Ev=0x0931b9e0 _ZdaPv=0x0807e79c */
#include "CHBList.h"

struct E12 {
    int a, b, c;
};

struct L08e60268 {
    int m_count;
    int m_cap;
    E12 *m_data;
    int check(int a, int b, int c) __asm__("FUN_08084924");
    void removeRange(int first, int last) __asm__("FUN_08e60268");
};
void L08e60268::removeRange(int first, int last)
{
    if (check(first, last, 779)) {
        int i = last + 1;
        int j = first;
        while (i < m_count)
            m_data[j++] = m_data[i++];
        m_count -= (last - first + 1);
    }
}

struct L08f5bc80 {
    int m_count;
    int m_cap;
    E12 *m_data;
    int check(int a, int b, int c) __asm__("FUN_08084924");
    void removeRange(int first, int last) __asm__("FUN_08f5bc80");
};
void L08f5bc80::removeRange(int first, int last)
{
    if (check(first, last, 779)) {
        int i = last + 1;
        int j = first;
        while (i < m_count)
            m_data[j++] = m_data[i++];
        m_count -= (last - first + 1);
    }
}

struct L08fda120 {
    int m_count;
    int m_cap;
    E12 *m_data;
    int check(int a, int b, int c) __asm__("FUN_08084924");
    void removeRange(int first, int last) __asm__("FUN_08fda120");
};
void L08fda120::removeRange(int first, int last)
{
    if (check(first, last, 779)) {
        int i = last + 1;
        int j = first;
        while (i < m_count)
            m_data[j++] = m_data[i++];
        m_count -= (last - first + 1);
    }
}

struct L092dcf7c {
    int m_count;
    int m_cap;
    E12 *m_data;
    int check(int a, int b, int c) __asm__("FUN_08084924");
    void removeRange(int first, int last) __asm__("FUN_092dcf7c");
};
void L092dcf7c::removeRange(int first, int last)
{
    if (check(first, last, 779)) {
        int i = last + 1;
        int j = first;
        while (i < m_count)
            m_data[j++] = m_data[i++];
        m_count -= (last - first + 1);
    }
}

struct L092dcfec {
    int m_count;
    int m_cap;
    E12 *m_data;
    int check(int a, int b, int c) __asm__("FUN_08084924");
    void removeRange(int first, int last) __asm__("FUN_092dcfec");
};
void L092dcfec::removeRange(int first, int last)
{
    if (check(first, last, 779)) {
        int i = last + 1;
        int j = first;
        while (i < m_count)
            m_data[j++] = m_data[i++];
        m_count -= (last - first + 1);
    }
}

struct L0934a5d4 {
    int m_count;
    int m_cap;
    E12 *m_data;
    int check(int a, int b, int c) __asm__("FUN_08084924");
    void removeRange(int first, int last) __asm__("FUN_0934a5d4");
};
void L0934a5d4::removeRange(int first, int last)
{
    if (check(first, last, 779)) {
        int i = last + 1;
        int j = first;
        while (i < m_count)
            m_data[j++] = m_data[i++];
        m_count -= (last - first + 1);
    }
}
int key08e67f14(void *k) __asm__("FUN_08e67f04");
int hashFind08e67f14(void *table, int key) __asm__("FUN_08c7c230");
bool hashContains08e67f14(void *table, void *k) __asm__("FUN_08e67f14");
bool hashContains08e67f14(void *table, void *k)
{
    return hashFind08e67f14(table, key08e67f14(k)) != 0;
}

int key08e6e468(void *k) __asm__("FUN_08e6e430");
int hashFind08e6e468(void *table, int key) __asm__("FUN_08c7c230");
bool hashContains08e6e468(void *table, void *k) __asm__("FUN_08e6e468");
bool hashContains08e6e468(void *table, void *k)
{
    return hashFind08e6e468(table, key08e6e468(k)) != 0;
}

int key08e71618(void *k) __asm__("FUN_087f2ea4");
int hashFind08e71618(void *table, int key) __asm__("FUN_08c7c230");
bool hashContains08e71618(void *table, void *k) __asm__("FUN_08e71618");
bool hashContains08e71618(void *table, void *k)
{
    return hashFind08e71618(table, key08e71618(k)) != 0;
}

int key08e76028(void *k) __asm__("FUN_08e76018");
int hashFind08e76028(void *table, int key) __asm__("FUN_08c7c230");
bool hashContains08e76028(void *table, void *k) __asm__("FUN_08e76028");
bool hashContains08e76028(void *table, void *k)
{
    return hashFind08e76028(table, key08e76028(k)) != 0;
}

struct B08e2c780 {
    B08e2c780();
    ~B08e2c780();
};

struct V08e2c780 : B08e2c780 {
    V08e2c780();
    virtual ~V08e2c780();
};

V08e2c780::V08e2c780()
{
}

struct T09361638 { int m[3]; };
struct S09361638 {
    T09361638 t;
    int v;
    S09361638(const T09361638 &a, const int &b);
};
S09361638::S09361638(const T09361638 &a, const int &b) : t(a), v(b)
{
}

struct T0936167c { int m[3]; };
struct S0936167c {
    T0936167c t;
    int v;
    S0936167c &operator=(const S0936167c &o);
};
S0936167c &S0936167c::operator=(const S0936167c &o)
{
    if (this != &o) {
        t = o.t;
        v = o.v;
    }
    return *this;
}

struct D0931b9e0 { ~D0931b9e0() {} int m_d[4]; };
template CHBList<D0931b9e0>::~CHBList();

struct B08e7810c {
    int m[15];
};
struct S08e7810c {
    short a;
    B08e7810c b;
};
B08e7810c *assignb08e7810c(B08e7810c *t, const B08e7810c *o) __asm__("FUN_08e6c818");
S08e7810c *assign08e7810c(S08e7810c *t, const S08e7810c *o) __asm__("FUN_08e7810c");
S08e7810c *assign08e7810c(S08e7810c *t, const S08e7810c *o)
{
    if (t != o) {
        t->a = o->a;
        assignb08e7810c(&t->b, &o->b);
    }
    return t;
}

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char sourceFile0936a5f4[] __asm__("d_09a183d0");
struct E0936a5f4 { int m[3]; };
void hbListCopy0936a5f4(E0936a5f4 *dst, const E0936a5f4 *src, int n) __asm__("FUN_0936a5f4");
void hbListCopy0936a5f4(E0936a5f4 *dst, const E0936a5f4 *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFile0936a5f4);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

extern const char sourceFile0936b4d4[] __asm__("d_09a1851c");
struct E0936b4d4 { int m[3]; };
void hbListCopy0936b4d4(E0936b4d4 *dst, const E0936b4d4 *src, int n) __asm__("FUN_0936b4d4");
void hbListCopy0936b4d4(E0936b4d4 *dst, const E0936b4d4 *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFile0936b4d4);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

extern const char sourceFile0936b674[] __asm__("d_09a1851c");
struct E0936b674 { int m[3]; };
void hbListCopy0936b674(E0936b674 *dst, const E0936b674 *src, int n) __asm__("FUN_0936b674");
void hbListCopy0936b674(E0936b674 *dst, const E0936b674 *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFile0936b674);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

extern const char sourceFile0936b5c0[] __asm__("d_09a1851c");
struct E0936b5c0 { int m[2]; };
void hbListCopy0936b5c0(E0936b5c0 *dst, const E0936b5c0 *src, int n) __asm__("FUN_0936b5c0");
void hbListCopy0936b5c0(E0936b5c0 *dst, const E0936b5c0 *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFile0936b5c0);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}
