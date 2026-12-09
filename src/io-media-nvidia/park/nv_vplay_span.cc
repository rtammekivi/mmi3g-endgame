/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gl_Ctl {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual int query(const char *path, unsigned int *a, unsigned int *b);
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
    virtual int more();
};

struct gl_Play;

struct gl_Sink {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual gl_Ctl *ctl();
    virtual void v4();
    virtual void v5();
    virtual int media();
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

struct gl_Rec {
    unsigned int len;
    char pad[32];
};

struct gl_Dev : gl_Base, gl_Src, gl_Base3 {
    char pad16[32];
    int title;
    char pad52[76];
    gl_Rec rec5[8];
    gl_Rec rec7[8];
};

char *gl_play_dir(gl_Play *p) __asm__("FUN_082069c0");
void gl_path_dir(char *buf, const char *dir, int b) __asm__("FUN_0825a900");
char *gl_path_str(char *buf) __asm__("FUN_0825ad80");
int gl_media_a(int m) __asm__("FUN_08202be0");
int gl_media_b(int m) __asm__("FUN_08202c00");
unsigned int gl_len_a(int m) __asm__("FUN_082692e0");
unsigned int gl_len_b(int m) __asm__("FUN_08267f80");
unsigned int gl_len_c(int m) __asm__("FUN_08267f60");

int gl_dev_span(gl_Dev *d, int a, int b, unsigned int c, unsigned int e, unsigned int *start, unsigned int *end) __asm__("FUN_08209340");
int gl_dev_span(gl_Dev *d, int a, int b, unsigned int c, volatile unsigned int e, unsigned int *start, unsigned int *volatile end)
{
    char dir[28];
    unsigned int qa;
    unsigned int qb;
    gl_Ctl *ctl = d->get()->ctl();
    int (**vt)(gl_Ctl *, const char *, unsigned int *, unsigned int *) = *(int (***)(gl_Ctl *, const char *, unsigned int *, unsigned int *))ctl;
    gl_path_dir(dir, gl_play_dir(d->get()->play()), d->title);
    vt[7](ctl, gl_path_str(dir), &qa, &qb);
    if (!(a == 5)) {
    if (b)
        { return 0; }
    if (!d->title) {
        *start = qa + (gl_len_a(gl_media_a(d->get()->media())) + c);
    } else {
        *start = qa + c;
        unsigned int l = gl_len_b(gl_media_b(d->get()->media()));
        *start += l;
    }
    e -= c;
    { register unsigned int s __asm__("r1") = *start; register unsigned int ee __asm__("r14") = e; __asm__("" : "+r" (ee)); s += ee; register unsigned int *p __asm__("r0") = end; __asm__("" : "+r" (s)); *p = s; }
    return 1;

}
        { register unsigned int *sp __asm__("r7") = start; register unsigned int v __asm__("r3") = qa + c; __asm__("" : "+r" (sp), "+r" (v)); *sp = v; }
        unsigned int l = gl_len_c(gl_media_b(({ gl_Sink *g_ = ({ gl_Src *o_ = (gl_Src *)((char *)d + 4); register gl_Src *ro_ __asm__("r4") = o_; register void **vt_ __asm__("r5") = *(void ***)o_; ((gl_Sink *(*)(gl_Src *))vt_[2])(ro_); }); register void **mv_ __asm__("r4") = *(void ***)g_; __asm__("" : "+r" (mv_)); ((int (*)(gl_Sink *))mv_[6])(g_); })));
        { register unsigned int s __asm__("r1") = *start + l; register unsigned int *p __asm__("r0") = end; *start = s; register unsigned int dc __asm__("r2") = e - c; __asm__("" : "+r" (dc)); s += dc; __asm__("" : "+r" (s)); *p = s; }
        return 1;

}

int gl_dev_span5(gl_Dev *d, int a, unsigned int i, unsigned int s, unsigned int e, unsigned int *start, unsigned int *end) __asm__("FUN_08209500");

int gl_dev_find(gl_Dev *d, int a, unsigned int i, unsigned int s, unsigned int e, unsigned int *start, unsigned int *end) __asm__("FUN_082095e0");

int gl_dev_span7(gl_Dev *d, int a, unsigned int i, unsigned int s, unsigned int e, unsigned int *start, unsigned int *end) __asm__("FUN_08209680");
