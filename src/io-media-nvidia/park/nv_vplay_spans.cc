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
int gl_path_dir(char *buf, const char *dir, int b) __asm__("FUN_0825a900");
char *gl_path_str(char *buf) __asm__("FUN_0825ad80");
int gl_media_a(int m) __asm__("FUN_08202be0");
int gl_media_b(int m) __asm__("FUN_08202c00");
unsigned int gl_len_a(int m) __asm__("FUN_082692e0");
unsigned int gl_len_b(int m) __asm__("FUN_08267f80");
unsigned int gl_len_c(int m) __asm__("FUN_08267f60");

int gl_dev_span(gl_Dev *d, int a, int b, unsigned int c, unsigned int e, unsigned int *start, unsigned int *end) __asm__("FUN_08209340");

int gl_dev_span5(gl_Dev *d, int a, unsigned int i, unsigned int s, unsigned int e, unsigned int *start, unsigned int *end) __asm__("FUN_08209500");
#ifndef NO5
int gl_dev_span5(gl_Dev *d, int a, unsigned int i, unsigned int s, unsigned int e, unsigned int *start, unsigned int *end)
{
    if (a == 5) {
        unsigned int base = 0;
        unsigned int last = d->rec5[i].len - 1;
        for (unsigned int j = 0; j < i; j++) {
            unsigned int n = d->rec5[j].len;
            base += n;
            last += n;
        }
        if (!(((s <= last) & (base <= e)) != 0))
            return 0;
        if (__builtin_expect(s >= base, 1))
            s -= base;
        else {
            __asm__ ("" : : "r" (s));
            s = 0;
        }
        *start = s;
        __asm__ volatile ("");
        if (__builtin_expect(e > last, 0)) {
            __asm__ ("" : : "r" (e));
            *end = d->rec5[i].len - 1;
            return 1;
        }
        e -= base;
    } else {
        if (i)
            return 0;
        *start = s;
    }
    *end = e;
    return 1;
}

#endif
int gl_dev_find(gl_Dev *d, int a, unsigned int i, unsigned int s, unsigned int e, unsigned int *start, unsigned int *end) __asm__("FUN_082095e0");

int gl_dev_span7(gl_Dev *d, int a, unsigned int i, unsigned int s, unsigned int e, unsigned int *start, unsigned int *end) __asm__("FUN_08209680");
#ifndef NO7
int gl_dev_span7(gl_Dev *d, int a, unsigned int i, unsigned int s, unsigned int e, unsigned int *start, unsigned int *end)
{
    if (a == 7) {
        unsigned int base = 0;
        unsigned int last = d->rec7[i].len - 1;
        for (unsigned int j = 0; j < i; j++) {
            unsigned int n = d->rec7[j].len;
            base += n;
            last += n;
        }
        if (!(((s <= last) & (base <= e)) != 0))
            return 0;
        if (__builtin_expect(s >= base, 1))
            s -= base;
        else {
            __asm__ ("" : : "r" (s));
            s = 0;
        }
        *start = s;
        __asm__ volatile ("");
        if (__builtin_expect(e > last, 0)) {
            __asm__ ("" : : "r" (e));
            *end = d->rec7[i].len - 1;
            return 1;
        }
        e -= base;
    } else {
        if (i)
            return 0;
        *start = s;
    }
    *end = e;
    return 1;
}
#endif
