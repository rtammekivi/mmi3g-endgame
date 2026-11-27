/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
struct NvCaps {
    int a0;
    int a1;
    int a2;
    int b0;
    int b1;
    int b2;
    int a3;
};

struct INvTarget {
    virtual int v0();
    virtual int v1();
    virtual int v2();
    virtual int v3();
    virtual int v4();
    virtual int v5();
    virtual int v6();
    virtual int v7();
    virtual int v8();
    virtual int v9();
    virtual int v10();
    virtual int v11();
    virtual int v12();
    virtual int v13();
    virtual int v14();
    virtual int v15();
    virtual int v16();
    virtual int GetCaps(NvCaps *c);
    virtual int v18();
    virtual int v19();
    virtual int v20();
    virtual int v21();
    virtual int GetCount(int *n);
    virtual int v23();
    virtual int v24();
    virtual int v25();
    virtual int v26();
    virtual int GetSize(int *w, int *h);
};

struct NvCapsReply {
    int x0;
    int x4;
    int err;
    int w;
    int h;
    int b0;
    int b1;
    int b2;
    int a0;
    int a1;
    int a2;
    int a3;
};

struct NvSpyBase {
    char x0[52];
    INvTarget *target;
};

struct CNvSpyHandler {
    char x0[124];
    NvSpyBase base;
    char xb4[8];
    NvCapsReply reply;
};

bool nv_spy_get_caps(CNvSpyHandler *s) __asm__("FUN_0816b1e0");
bool nv_spy_get_caps(CNvSpyHandler *s)
{
    NvCaps c;
    c.a0 = -1;
    c.a1 = -1;
    c.a2 = -1;
    c.a3 = -1;
    c.b0 = 0;
    c.b1 = 0;
    c.b2 = 0;
    bool ok = s->base.target->GetCaps(&c) >= 0;
    if (ok)
        ok = s->base.target->GetCount(&c.b1) >= 0;
    if (ok && c.b1) {
        s->base.target->GetSize(&s->reply.w, &s->reply.h);
        s->reply.err = 0;
        s->reply.b0 = c.b0;
        s->reply.a0 = c.a0;
        s->reply.a1 = c.a1;
        s->reply.a2 = c.a2;
        s->reply.b2 = c.b2;
        s->reply.b1 = c.b1;
        s->reply.a3 = c.a3;
    } else
        s->reply.err = 0x8000000a;
    return true;
}
