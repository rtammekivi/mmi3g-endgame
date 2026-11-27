/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
__asm__("_ZTV7nv_base = d_082a60b8");
__asm__("_ZTV6nv_obj = d_082a5ec8");

struct nv_closer {
    virtual void v0();
    virtual void close(int h);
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
    void stop() __asm__("FUN_080a3f20");
    char pad[60];
    nv_handle m;
};

nv_obj::~nv_obj()
{
    stop();
    m.reset();
}
