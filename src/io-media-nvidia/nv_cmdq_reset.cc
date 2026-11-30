/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */

struct fsq_notify {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual int Notify(int id, int what);
};

struct fsq_scope {
    fsq_notify *n;
    int what;
    int id;
    fsq_scope(fsq_notify *nn, int i, int w, int start) : n(nn), what(w), id(i)
    {
        if (n && id != -1)
            n->Notify(id, start);
    }
    ~fsq_scope()
    {
        if (n && id != -1)
            n->Notify(id, what);
    }
};

struct fsq_unk {
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};

struct fsq_cb;

struct fsq_ctl {
    int x0;
    fsq_cb *cb;
    int x8;
    int state;
};

struct fsq_obj {
    virtual void m0();
    char pad[60];
    fsq_ctl ctl;
    char pad50[0x18c - 0x50];
    char bufs[0x1e8 - 0x18c];
    fsq_unk *x1e8;
    int notify_id;
    fsq_notify *notify;
    int reset() __asm__("FUN_081a11a0");
};

int fsq_buf_destroy(void *b) __asm__("FUN_08106ba0");

static inline void fsq_release(fsq_unk *&p)
{
    fsq_unk *t = p;
    if (t) {
        p = 0;
        t->Release();
    }
}

int fsq_obj::reset()
{
    fsq_scope sc(notify, notify_id, 6, 1);
    ctl.state = 0;
    ctl.x8 = 0;
    fsq_release(x1e8);
    fsq_buf_destroy(bufs);
    return 0;
}
