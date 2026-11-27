/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gl_Msg {
    int id;
    union {
        char name[28];
        int w[7];
    };
    int b;
    int c;
};

struct gl_Recv {
    virtual void d1();
    virtual void d0();
    virtual int open(const char *name, int b, int c);
    virtual int c1();
    virtual int c2();
    virtual int c3();
    virtual int c4();
    virtual int c5();
    virtual int c6();
    virtual int c7(int a);
    virtual int c8(int a, int b);
    virtual int c9();
};

int gl_dispatch(gl_Recv *r, gl_Msg *m) __asm__("FUN_08206dc0");
int gl_dispatch(gl_Recv *r, gl_Msg *m)
{
    switch (m->id) {
    case 0:
        return r->open(m->name, m->b, m->c);
    case 1:
        return r->c1();
    case 2:
        return r->c2();
    case 3:
        return r->c3();
    case 4:
        return r->c4();
    case 5:
        return r->c5();
    case 6:
        return r->c6();
    case 7:
        return r->c7(m->w[0]);
    case 8:
        return r->c8(m->w[0], m->w[1]);
    case 9:
        return r->c9();
    }
    return 0x8000000b;
}
