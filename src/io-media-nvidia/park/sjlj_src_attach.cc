/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
__asm__("_ZN7nv_lockC1EPv = FUN_08165640");
__asm__("_ZN7nv_lockD1Ev = FUN_08165740");
struct nv_lock {
    int x[2];
    nv_lock(void *m);
    ~nv_lock();
};

struct nv_src {
    virtual void v0();
    virtual void v1();
    virtual long long length();
};

struct nv_slot {
    char pad[40];
    long long len;
    nv_src *src;
};

struct nv_player {
    char pad[88];
    int mtx[9];
    nv_slot slot;
    char pad2[32];
    nv_src def;
    void attach(nv_src *s) __asm__("FUN_080b24c0");
};

void nv_player::attach(nv_src *s)
{
    nv_lock l(mtx);
    if (s)
        slot.src = s;
    else
        slot.src = &def;
    slot.len = slot.src->length();
}
