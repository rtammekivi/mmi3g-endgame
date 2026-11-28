/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
struct fk_lock {
    int d[2];
    fk_lock(void *m);
    ~fk_lock();
};
__asm__(".set _ZN7fk_lockC1EPv, FUN_08165640");
__asm__(".set _ZN7fk_lockD1Ev, FUN_08165740");

struct fk_sysclk {
    virtual void v0();
    virtual void v1();
    virtual long long get();
};

struct fk_src {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void probe();
    char pad[84];
    char lock[84];
    fk_sysclk *sys;
    char pad2[92];
    long long start;
    char pad3[8];
    double k;
};

long long fk_src_now(fk_src *s) __asm__("FUN_081790e0");
long long fk_src_now(fk_src *s)
{
    fk_lock l(s->lock);
    s->probe();
    long long t = s->sys->get();
    if (s->start == 0)
        s->start = t;
    t += (long long)((double)(unsigned long long)(t - s->start) * s->k / 10000.0);
    return t;
}
