/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct au_cmd {
    int type;
    union {
        struct { int a; int b; long long c; int d; } i2l;
        float f;
        struct { int a; int b; int c; int d; int e; } i5;
        struct { long long v; int pad[3]; int x; int y; } l2i;
        int a;
    } u;
};

struct au_player {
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
    virtual int play();
    virtual int seek(int a, int b, long long c);
    virtual int set_rate(float f);
    virtual int set_repeat(int a);
    virtual int set_window(int a, int b, int c, int d, int e);
    virtual int set_crop(int a, int b, int c, int d, int e);
    virtual int seek_from(int x, int y, long long v);
    virtual int seek_to(int x, int y, long long v);
    virtual int set_a(int a);
    virtual int set_b(int a);
    virtual int set_c(int a);
    virtual int set_d(int a);
    virtual int v41();
    virtual int pause();
    virtual int stop();
    int exec(au_cmd *c);
};

int au_cmd_exec(au_player *self, au_cmd *c) __asm__("FUN_080b3360");

int au_cmd_exec(au_player *self, au_cmd *c)
{
    switch (c->type) {
    case 0:
        return self->play();
    case 1:
        return self->seek(c->u.i2l.a, c->u.i2l.b, c->u.i2l.c);
    case 2:
        return self->set_rate(c->u.f);
    case 3:
        return self->set_repeat(c->u.a);
    case 4:
        return self->set_window(c->u.i5.a, c->u.i5.b, c->u.i5.c, c->u.i5.d, c->u.i5.e);
    case 5:
        return self->set_crop(c->u.i5.a, c->u.i5.b, c->u.i5.c, c->u.i5.d, c->u.i5.e);
    case 6:
        return self->seek_from(c->u.l2i.x, c->u.l2i.y, c->u.l2i.v);
    case 7:
        return self->seek_to(c->u.l2i.x, c->u.l2i.y, c->u.l2i.v);
    case 8:
        return self->set_a(c->u.a);
    case 9:
        return self->set_b(c->u.a);
    case 10:
        return self->set_c(c->u.a);
    case 11:
        return self->set_d(c->u.a);
    case 12:
        return self->pause();
    case 13:
        return self->stop();
    }
    return 0x8000000c;
}
