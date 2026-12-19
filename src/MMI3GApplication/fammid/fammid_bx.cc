/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9L083298ccC1Ev=0x0832b3a0 _ZN9L083298ccD1Ev=0x08328cac _ZN9L08329a74C1Ev=0x08328944 _ZN9L08329a74D1Ev=0x083288a0 _ZN9L08329e44C1Ev=0x08328cc4 _ZN9L08329e44D1Ev=0x08305d40 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct L083298cc {
    L083298cc();
    ~L083298cc();
    int v[3];
};
void *get083298cc(char *m) __asm__("FUN_08327aa6");
unsigned cnt083298cc(void *p) __asm__("FUN_083337fc");
int at083298cc(void *p, unsigned i, L083298cc *t) __asm__("FUN_08333994");
int app083298cc(L083298cc *t, void *o) __asm__("FUN_0832b494");
int f083298cc(char *self, void **o) __asm__("FUN_083298cc");
int f083298cc(char *self, void **o)
{
    register unsigned i __asm__("r10") = 0;
    char *m = self + 4;
    unsigned n = cnt083298cc(get083298cc(m));
    if (!(*(int (**)(void *, unsigned))((char *)*o + 28))(o, n))
        goto out;
    if (i >= n)
        goto out;
    int r;
top:
    {
        L083298cc t;
        at083298cc(get083298cc(m), i++, &t);
        r = app083298cc(&t, o);
    }
    if (!r)
        goto out;
    if (i < n)
        goto top;
out:
    return 1;
}

struct L08329a74 {
    L08329a74();
    ~L08329a74();
    int v[2];
};
void *get08329a74(char *m) __asm__("FUN_0831c4d0");
unsigned cnt08329a74(void *p) __asm__("FUN_0831c4e0");
int at08329a74(void *p, unsigned i, L08329a74 *t) __asm__("FUN_0831cf24");
int app08329a74(L08329a74 *t, void *o) __asm__("FUN_08329e44");
int f08329a74(char *self, void **o) __asm__("FUN_08329a74");
int f08329a74(char *self, void **o)
{
    register unsigned i __asm__("r10") = 0;
    char *m = self + 4;
    unsigned n = cnt08329a74(get08329a74(m));
    if (!(*(int (**)(void *, unsigned))((char *)*o + 28))(o, n))
        goto out;
    if (i >= n)
        goto out;
    int r;
top:
    {
        L08329a74 t;
        at08329a74(get08329a74(m), i++, &t);
        r = app08329a74(&t, o);
    }
    if (!r)
        goto out;
    if (i < n)
        goto top;
out:
    return 1;
}

struct L08329e44 {
    L08329e44();
    ~L08329e44();
    int v[2];
};
void *get08329e44(char *m) __asm__("FUN_0831a880");
unsigned cnt08329e44(void *p) __asm__("FUN_08327f78");
int at08329e44(void *p, unsigned i, L08329e44 *t) __asm__("FUN_08328100");
int app08329e44(L08329e44 *t, void *o) __asm__("FUN_08329b10");
int f08329e44(char *self, void **o) __asm__("FUN_08329e44");
int f08329e44(char *self, void **o)
{
    register unsigned i __asm__("r10") = 0;
    char *m = self + 4;
    unsigned n = cnt08329e44(get08329e44(m));
    if (!(*(int (**)(void *, unsigned))((char *)*o + 28))(o, n))
        goto out;
    if (i >= n)
        goto out;
    int r;
top:
    {
        L08329e44 t;
        at08329e44(get08329e44(m), i++, &t);
        r = app08329e44(&t, o);
    }
    if (!r)
        goto out;
    if (i < n)
        goto top;
out:
    return 1;
}
