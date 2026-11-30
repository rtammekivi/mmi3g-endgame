/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _Znwj=0x08045c60 _ZdlPv=0x08045420 */
struct pc_obj {
    pc_obj(int size);
    virtual void v0();
    virtual int release();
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
    virtual int init(void *p, int n);
    virtual int open(void *a, void *b, void *c);
    char d[108];
};
__asm__(".set _ZN6pc_objC1Ei, FUN_08246640");

static inline int ok(int r) { return r >= 0; }
static inline int failed(int r) { return r < 0; }

int pc_create(void *a, void *b, void *c, void **out, void *p, int big) __asm__("FUN_08183b00");
int pc_create(void *a, void *b, void *c, void **out, void *p, int big)
{
    if (!out)
        return 0x8000000a;
    int size = 0x1000;
    if (big)
        size = 0x40000;
    *out = 0;
    pc_obj *o = new pc_obj(size);
    int r = o->init(p, -1);
    if (ok(r)) {
        r = o->open(a, b, c);
        if (ok(r))
            *out = (char *)o + ((int *)*(void **)o)[-37];
    }
    if (failed(r))
        o->release();
    return r;
}
