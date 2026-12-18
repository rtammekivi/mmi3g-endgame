/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-irc/hb */
/* asmtree-syms: _ZdaPv=0x0806a4d4 */

struct I08047860 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual long long v5(int a, int n);
};
I08047860 *f0804787e(I08047860 *i, int a)
{
    i->v5(a, 2);
    return i;
}

I08047860 *f0805242c(I08047860 *i, int a) __asm__("FUN_08069498");
I08047860 *f0805242c(I08047860 *i, int a)
{
    i->v5(a, 1);
    return i;
}

I08047860 *f0805244a(I08047860 *i, int a) __asm__("FUN_080694b6");
I08047860 *f0805244a(I08047860 *i, int a)
{
    i->v5(a, 1);
    return i;
}
void g08054124(void *p) __asm__("FUN_080698f0");

void f080541b8(void **p, void *const *q) __asm__("FUN_08069984");
void f080541b8(void **p, void *const *q)
{
    void *v = *q;
    *p = v;
    if (v)
        g08054124(v);
}

extern char d080806ac[] __asm__("d_08076294");
void f080547c0(char *p) __asm__("FUN_08069ec8");
void f080547c0(char *p)
{
    if (p == d080806ac)
        return;
    if (p != 0)
        operator delete[](p);
}

struct S080586b0 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
};
extern S080586b0 *d0807fabc __asm__("d_080752f4");
S080586b0 *g08058484() __asm__("FUN_0806ae44");

int f08058700() __asm__("FUN_0806b070");
int f08058700()
{
    S080586b0 *s = d0807fabc;
    if (!s)
        s = g08058484();
    return s->m_4;
}
