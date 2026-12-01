/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
__asm__("_ZTV7nv_base = d_082a60b8");
__asm__("_ZTV6nv_obj = d_082a5ec8");
__asm__(".global FUN_080a38a0\n.set FUN_080a38a0, _ZN6nv_objD2Ev");
__asm__(".global FUN_080a3980\n.set FUN_080a3980, _ZN6nv_objD1Ev");
__asm__(".global FUN_080a3a60\n.set FUN_080a3a60, _ZN6nv_objD0Ev");

struct nv_closer {
    virtual void v0();
    virtual int close(int h);
};

struct nv_handle {
    char pad[52];
    nv_closer *owner;
    int h;
    void reset()
    {
        if (owner && h != -1) {
            owner->close(h);
            h = -1;
        }
    }
};

struct nv_base {
    virtual void key();
    virtual ~nv_base() {}
};

struct nv_obj : nv_base {
    virtual void key();
    virtual ~nv_obj();
    int stop() __asm__("FUN_080a3f20");
    char pad[60];
    nv_handle m;
};

nv_obj::~nv_obj()
{
    stop();
    m.reset();
}
