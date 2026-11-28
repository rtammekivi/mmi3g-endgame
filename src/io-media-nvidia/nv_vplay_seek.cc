/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-regmove */
struct gl_Ctl {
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
    virtual int stop();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual int run(int a, int b, int c, int e);
    virtual void v27();
    virtual int resume();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual int seek(int v);
};

struct gl_Play;

struct gl_Sink {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual gl_Ctl *ctl();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual gl_Play *play();
};

struct gl_Src {
    virtual void d1();
    virtual void d0();
    virtual gl_Sink *get();
    int v;
};

struct gl_Base3 {
    virtual void d1();
};

struct gl_Base {
    virtual void d1();
};

struct gl_Dev : gl_Base, gl_Src, gl_Base3 {
    char pad16[24];
    int running;
    int mode;
    int f48;
    int f52;
    int b;
    int c;
    int e;
    int f68;
    int f72;
    int f76;
    int f80;
    int f84;
};

int gl_dev_stop(gl_Dev *d) __asm__("FUN_08208600");

int gl_dev_resume(gl_Dev *d) __asm__("FUN_08208520");

int gl_dev_seek(gl_Dev *d, int v) __asm__("FUN_08208560");
int gl_dev_seek(gl_Dev *d, int v)
{
    int r = d->get()->ctl()->seek(v);
    if (r < 0)
        return r;
    d->e = v;
    return 0;
}

int gl_dev_halt(gl_Dev *d) __asm__("FUN_082085c0");
