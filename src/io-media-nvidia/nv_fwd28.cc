/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct fo_unk {
    virtual int AddRef();
    virtual int Release();
    int pad[2];
    int id;
};

struct fo_inner {
    virtual int m0(int a, int b, int c);
    virtual int m1(int a, int b, int c);
    virtual int m2(int a, int b, int c);
    virtual int m3(int a, int b, int c);
    virtual int m4(int a, int b, int c);
    virtual int m5(int a, int b, int c);
    virtual int m6(int a, int b, int c);
    virtual int m7(int a, int b, int c);
    virtual int m8(int a, int b, int c);
    virtual int m9(int a, int b, int c);
    virtual int m10(int a, int b, int c);
    virtual int m11(int a, int b, int c);
};

struct fo_obj {
    char pad[28];
    fo_inner *inner;
    char pad2[0x1188 - 32];
    int state;
};

int fo_attach(fo_obj *p, fo_unk *u, int a, int b) __asm__("FUN_0818b820");
int fo_attach(fo_obj *p, fo_unk *u, int a, int b)
{
    u->AddRef();
    int r = p->inner->m2(a, b, u->id);
    if (r < 0) {
        u->Release();
        return r;
    }
    return 0;
}

int fo_state(fo_obj *p)
{
    return p->state;
}

int fo_b8c0(fo_obj *p, int a, int b, int c) __asm__("FUN_0818b8c0");
int fo_b8c0(fo_obj *p, int a, int b, int c)
{
    return p->inner->m9(a, b, c);
}

void fo_b8e0(fo_obj *p)
{
}

void fo_b900(fo_obj *p)
{
}

int fo_b920(fo_obj *p, int a, int b, int c) __asm__("FUN_0818b920");
int fo_b920(fo_obj *p, int a, int b, int c)
{
    return p->inner->m11(a, b, c);
}

void fo_b940(fo_obj *p, int f, int x, int c, int a, int b)
{
    if (~f < 0)
        p->inner->m10(a, b, c);
}

int fo_b980(fo_obj *p, int a, int b, int c) __asm__("FUN_0818b980");
int fo_b980(fo_obj *p, int a, int b, int c)
{
    return p->inner->m4(a, b, c);
}

int fo_b9a0(fo_obj *p, int a, int b, int c) __asm__("FUN_0818b9a0");
int fo_b9a0(fo_obj *p, int a, int b, int c)
{
    return p->inner->m9(a, b, c);
}

int fo_b9c0(fo_obj *p, int a, int b, int c) __asm__("FUN_0818b9c0");
int fo_b9c0(fo_obj *p, int a, int b, int c)
{
    return p->inner->m7(a, b, c);
}

int fo_b9e0(fo_obj *p, int a, int b, int c) __asm__("FUN_0818b9e0");
int fo_b9e0(fo_obj *p, int a, int b, int c)
{
    return p->inner->m3(a, b, c);
}

int fo_ba00(fo_obj *p, int a, int b, int c) __asm__("FUN_0818ba00");
int fo_ba00(fo_obj *p, int a, int b, int c)
{
    return p->inner->m9(a, b, c);
}

int fo_ba20(fo_obj *p, int a, int b, int c) __asm__("FUN_0818ba20");
int fo_ba20(fo_obj *p, int a, int b, int c)
{
    return p->inner->m6(a, b, c);
}

void fo_ba40(fo_obj *p)
{
}

int fo_ba60(fo_obj *p, int a, int b, int c) __asm__("FUN_0818ba60");
int fo_ba60(fo_obj *p, int a, int b, int c)
{
    return p->inner->m5(a, b, c);
}

int fo_ba80(fo_obj *p, int a, int b, int c) __asm__("FUN_0818ba80");
int fo_ba80(fo_obj *p, int a, int b, int c)
{
    return p->inner->m9(a, b, c);
}

int fo_baa0(fo_obj *p, int a, int b, int c) __asm__("FUN_0818baa0");
int fo_baa0(fo_obj *p, int a, int b, int c)
{
    return p->inner->m8(a, b, c);
}
