/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: strcpy=0x08044fb8 */
extern "C" char *strcpy(char *d, const char *s);

struct gl_Ctl {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int v4(int b, const char *n);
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
    virtual int v22();
    virtual void v23();
    virtual int v24();
    virtual int v25();
    virtual int run(int a, int b, int c, int e);
    virtual void v27();
    virtual int resume();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual int v35(int v);
    virtual int seek(int v);
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual int size(const char *n, unsigned *v);
};

struct gl_Play;

struct gl_St {
    char pad[64];
    int busy;
};

struct gl_Sink {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual gl_Ctl *ctl();
    virtual gl_St *st();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual gl_Play *play();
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
    virtual int v22();
};

struct gl_Src {
    virtual void d1();
    virtual void d0();
    virtual gl_Sink *get();
    int v;
};

struct gl_Ent {
    char name[28];
    unsigned len;
    unsigned start;
};

struct gl_Name {
    char d[28];
    gl_Name(const char *dir, int a, int b, int c);
    const char *str() throw() __asm__("FUN_0825ad80");
};
__asm__(".set _ZN7gl_NameC1EPKciii, FUN_0825aaa0");

const char *gl_dir(gl_Play *p) __asm__("FUN_082069c0");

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
    char lock[8];
    int f96;
    gl_Ent ent[8];
    char pad388[0x2a4 - 388];
    char q1[0x2d4 - 0x2a4];
    char q2[0x304 - 0x2d4];
    int e1[10];
    int e2[4];
    int f33c[6];
    int pend1;
    int f358[3];
    int pend2;
    int f368[3];
};

struct gl_Lock {
    int w[2];
};

void gl_lock(gl_Lock *l, void *m) __asm__("FUN_08165640");
void gl_unlock(gl_Lock *l) __asm__("FUN_08165740");
int gl_q1_get(void *q, void *v, int t) __asm__("FUN_0820c040");
void gl_q1_flush(void *q) __asm__("FUN_0820c140");
int gl_q2_get(void *q, void *v, int t) __asm__("FUN_0820c1e0");
void gl_q2_flush(void *q) __asm__("FUN_0820c2e0");

int gl_dev_stop(gl_Dev *d) __asm__("FUN_08208600");

int gl_dev_resume(gl_Dev *d) __asm__("FUN_08208520");

int gl_dev_seek(gl_Dev *d, int v) __asm__("FUN_08208560");

int gl_dev_halt(gl_Dev *d) __asm__("FUN_082085c0");
int gl_dev_halt(gl_Dev *d)
{
    gl_dev_stop(d);
    return d->get()->ctl()->stop();
}

int gl_dev_stop(gl_Dev *d)
{
    if (!d->running)
        return 0;
    int r = d->get()->ctl()->v24();
    if (r)
        return r;
    if (d->get()->st()->busy) {
        d->get()->st()->busy = 0;
    } else {
        if (!d->pend1) {
            d->get()->ctl()->v35(d->e1[1]);
            d->pend1 = 1;
        }
        while (gl_q1_get(d->q1, d->e1, 0))
            d->get()->ctl()->v35(d->e1[1]);
        gl_q1_flush(d->q1);
        if (d->pend2) {
            d->get()->ctl()->v35(d->e2[1]);
            d->pend2 = 0;
        }
        while (gl_q2_get(d->q2, d->e2, 0))
            d->get()->ctl()->v35(d->e2[1]);
    }
    gl_q2_flush(d->q2);
    {
        gl_Lock l;
        gl_lock(&l, d->lock);
        d->f96 = 0;
        gl_unlock(&l);
    }
    d->get()->v22();
    d->running = 0;
    d->f68 = 1;
    d->f72 = 0;
    d->f76 = 0;
    d->f358[0] = 1;
    d->f358[1] = 1;
    d->f358[2] = 1;
    d->f368[0] = 1;
    d->f368[1] = 1;
    d->f368[2] = 1;
    return 0;
}

int gl_dev_aobs(gl_Dev *d, int a, int b) __asm__("FUN_08208880");
int gl_dev_aobs(gl_Dev *d, int a, int b)
{
    if (b == d->f48)
        return 0;
    int r = d->get()->ctl()->v4(b, gl_Name(gl_dir(d->get()->play()), a, b, 1).str());
    if (r)
        return r;
    if (d->get()->ctl()->v25() && b) {
        unsigned sum = 0;
        for (unsigned i = 0; i < 8; i++) {
            const char *n = gl_Name(gl_dir(d->get()->play()), 5, b, i + 1).str();
            strcpy(d->ent[i].name, n);
            d->ent[i].start = sum;
            unsigned size;
            r = d->get()->ctl()->size(n, &size);
            if (r == 0)
                d->ent[i].len = (size + 0x7ff) >> 11;
            else if (r == (int)0x80000046)
                d->ent[i].len = 0;
            else
                return r;
            sum += d->ent[i].len;
        }
    }
    d->f48 = b;
    return 0;
}
