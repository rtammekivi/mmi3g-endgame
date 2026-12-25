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

struct gl_VName {
    char d[28];
    gl_VName(const char *dir, int title);
    const char *str() throw() __asm__("FUN_0825ad80");
};
__asm__(".set _ZN8gl_VNameC1EPKci, FUN_0825a900");

struct gl_Dev : gl_Base, gl_Src, gl_Base3 {
    char pad16[32];
    int title;
    char pad52[76];
    gl_Rec rec5[8];
    gl_Rec rec7[8];
};

const char *gl_play_dir(gl_Play *p) __asm__("FUN_082069c0");
int gl_media_a(int m) __asm__("FUN_08202be0");
int gl_media_b(int m) __asm__("FUN_08202c00");
unsigned int gl_len_a(int m) __asm__("FUN_082692e0");
unsigned int gl_len_b(int m) __asm__("FUN_08267f80");
unsigned int gl_len_c(int m) __asm__("FUN_08267f60");

int gl_dev_span(gl_Dev *d, int a, int b, unsigned int c, unsigned int e, unsigned int *start, unsigned int *end) __asm__("FUN_08209340");
int gl_dev_span(gl_Dev *d, int a, int b, unsigned int c, unsigned int e, unsigned int *start, unsigned int *end)
{
    unsigned int qa;
    unsigned int qb;
    d->get()->ctl()->query(gl_VName(gl_play_dir(d->get()->play()), d->title).str(), &qa, &qb);
    if (a != 5) {
        if (b)
            return 0;
        if (!d->title) {
            *start = qa + (gl_len_a(gl_media_a(d->get()->media())) + c);
        } else {
            *start = qa + c;
            *start += gl_len_b(gl_media_b(d->get()->media()));
        }
        *end = *start + (e - c);
        return 1;
    } else {
        *start = qa + c;
        *start += gl_len_c(gl_media_b(d->get()->media()));
        *end = *start + (e - c);
        return 1;
    }
}
