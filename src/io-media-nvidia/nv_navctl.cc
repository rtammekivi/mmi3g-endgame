/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gm_dvd3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void *info();
};

struct gm_sub3 {
    virtual void v0();
    virtual void v1();
    virtual gm_dvd3 *get();
};

int gm_caps(void *p) __asm__("FUN_082010c0");
void *gm_pg(void *p) __asm__("FUN_082145e0");
int gm_cur_pg(void *p) __asm__("FUN_08215420");
int gm_pg_valid(void *pg, int n) __asm__("FUN_0826a8c0");
int gm_stop(void *p) __asm__("FUN_082118c0");
int gm_resume(void *p, int x) __asm__("FUN_08214ce0");

struct gm_nc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual int f32();
    virtual int f36();
    virtual int f40();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual int f56();
    virtual void v15();
    virtual void v16();
    virtual int f68();

    int x4;
    char sub_[4];

    gm_sub3 *sub() { return (gm_sub3 *)sub_; }
    void Reset() __asm__("FUN_0820d1e0");
};

void gm_nc::Reset()
{
    if (!(gm_caps(sub()->get()->info()) & 0x80000)) {
        void *pg = gm_pg(this);
        if (!gm_pg_valid(pg, gm_cur_pg(this))) {
            gm_resume(this, 0);
            goto done;
        }
    }
    gm_stop(this);
done:
    f68();
}

int gm_call56(gm_nc *p) __asm__("FUN_0820d2a0");
int gm_call56(gm_nc *p)
{
    return p->f56();
}

int gm_call40(gm_nc *p) __asm__("FUN_0820d2c0");
int gm_call40(gm_nc *p)
{
    return p->f40();
}

int gm_call32(gm_nc *p) __asm__("FUN_0820d2e0");
int gm_call32(gm_nc *p)
{
    return p->f32();
}

int gm_call36(gm_nc *p) __asm__("FUN_0820d300");
int gm_call36(gm_nc *p)
{
    return p->f36();
}
