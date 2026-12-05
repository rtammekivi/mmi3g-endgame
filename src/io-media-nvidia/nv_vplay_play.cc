/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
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
    virtual int start(const char *n, unsigned s, unsigned e, int f);
    virtual int play(const char *n, unsigned s, unsigned e, int f);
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
    virtual void *title();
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

struct gl_AName {
    char d[28];
    gl_AName(const char *dir, int a, int b, int c);
    const char *str() throw() __asm__("FUN_0825ad80");
};
__asm__(".set _ZN8gl_ANameC1EPKciii, FUN_0825ad40");

const char *gl_dir(gl_Play *p) __asm__("FUN_082069c0");
const char *gl_vdir(gl_Play *p) __asm__("FUN_08206a00");
int gl_aob_only(gl_Play *p) __asm__("FUN_08205dc0");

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
    char pad88[0x3f4 - 88];
    int aob;
};

int gl_dev_find(gl_Dev *d, int a, unsigned i, unsigned s, unsigned e, unsigned *start, unsigned *end) __asm__("FUN_082095e0");
int gl_dev_span7(gl_Dev *d, int a, unsigned i, unsigned s, unsigned e, unsigned *start, unsigned *end) __asm__("FUN_08209680");
int gl_play_mode(gl_Play *p) __asm__("FUN_08205e00");
int gl_title_vts(void *t) __asm__("FUN_08202de0");
int gl_title_ats(void *t) __asm__("FUN_08202e20");
int gl_dev_set_vts(gl_Dev *d, int m, int v) __asm__("FUN_08208880");
int gl_dev_set_ats(gl_Dev *d, int m, int v) __asm__("FUN_08208a60");

int gl_dev_play(gl_Dev *d, unsigned first, unsigned last, int flag) __asm__("FUN_08207b00");
int gl_dev_play(gl_Dev *d, unsigned first, unsigned last, int flag)
{
    int mode = gl_play_mode(d->get()->play());
    if (mode != 6) {
        if (mode == 7) {
            d->aob = gl_aob_only(d->get()->play());
            if (d->aob) {
                int v = gl_title_vts(d->get()->title());
                int r = gl_dev_set_vts(d, 7, v);
                if (r)
                    return r;
                d->f48 = v;
            } else {
                int v = gl_title_ats(d->get()->title());
                int r = gl_dev_set_ats(d, 7, v);
                if (r)
                    return r;
                d->f52 = v;
            }
        } else {
            int v = gl_title_vts(d->get()->title());
            int r = gl_dev_set_vts(d, mode, v);
            if (r)
                return r;
            d->f48 = v;
        }
    }
    d->mode = mode;
    d->b = first;
    d->c = last;
    d->e = flag;
    d->f80 = 0;
    d->f84 = 0;
    if (mode == 6) {
        const char *n = gl_Name(gl_vdir(d->get()->play()), 6, 0, 0).str();
        int r = d->get()->ctl()->start(n, first, last, flag);
        if (r)
            return r;
    } else if (mode == 7) {
        int once = 1;
        if (gl_aob_only(d->get()->play())) {
            for (unsigned i = 0; i < 8; i++) {
                unsigned start, end;
                if (gl_dev_find(d, d->mode, i, first, last, &start, &end)) {
                    d->c = end;
                    const char *n = gl_Name(gl_dir(d->get()->play()), d->mode, d->f48, i + 1).str();
                    int r;
                    if (once) {
                        r = d->get()->ctl()->start(n, start, end, flag);
                        once = 0;
                    } else
                        r = d->get()->ctl()->play(n, start, end, 0);
                    if (r)
                        return r;
                }
                if (!d->get()->ctl()->v25())
                    break;
            }
        } else {
            for (unsigned i = 0; i < 8; i++) {
                unsigned start, end;
                if (gl_dev_span7(d, d->mode, i, first, last, &start, &end)) {
                    const char *n = gl_AName(gl_vdir(d->get()->play()), d->mode, d->f52, i + 1).str();
                    int r;
                    if (once) {
                        r = d->get()->ctl()->start(n, start, end, flag);
                        once = 0;
                    } else
                        r = d->get()->ctl()->play(n, start, end, 0);
                    if (r)
                        return r;
                }
            }
        }
    } else {
        int once = 1;
        for (unsigned i = 0; i < 8; i++) {
            unsigned start, end;
            if (gl_dev_find(d, d->mode, i, first, last, &start, &end)) {
                d->c = end;
                const char *n = gl_Name(gl_dir(d->get()->play()), d->mode, d->f48, i + 1).str();
                int r;
                if (once) {
                    r = d->get()->ctl()->start(n, start, end, flag);
                    once = 0;
                } else
                    r = d->get()->ctl()->play(n, start, end, 0);
                if (r)
                    return r;
            }
            if (!d->get()->ctl()->v25())
                break;
        }
    }
    d->running = 1;
    return 0;
}
