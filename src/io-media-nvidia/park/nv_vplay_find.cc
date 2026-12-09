/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-regmove */
struct gl_Ctl {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int load(const char *path, int a, int b);
    virtual void v6();
    virtual int query(const char *path, int *a, int *b);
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
};

int gl_dev_check(gl_Dev *d, int a, int b) __asm__("FUN_08208880");
int gl_dev_find(gl_Dev *d, int a, unsigned int i, int c, int e, int *x, int *y) __asm__("FUN_082095e0");
char *gl_play_dir(gl_Play *p) __asm__("FUN_082069c0");
void gl_path_dir(char *buf, const char *dir, int b) __asm__("FUN_0825a900");
void gl_path_file(char *buf, const char *dir, int a, int b, unsigned int n) __asm__("FUN_0825aaa0");
char *gl_path_str(char *buf) __asm__("FUN_0825ad80");

int gl_dev_open(gl_Dev *d, int a, int b, int c, int e) __asm__("FUN_08207440");
int gl_dev_open(gl_Dev *d, int a, int b, int c, int e)
{
    char dir[32];
    char file[24];
    int qa = 0;
    int qb;
    int fa;
    int fb;
    int r = gl_dev_check(d, a, b);
    if (r == 0) {
        gl_Ctl *ctl = d->get()->ctl();
        int (**vt)(gl_Ctl *, const char *, int *, int *) = *(int (***)(gl_Ctl *, const char *, int *, int *))ctl;
        gl_path_dir(dir, gl_play_dir(d->get()->play()), b);
        vt[7](ctl, gl_path_str(dir), &qa, &qb);
        register __typeof__(1) k_1 __asm__("r5") = 1;
        for (unsigned int i = 0; i < 8; i++) {
            if (gl_dev_find(d, a, i, c, c, &fa, &fb)) {
                gl_path_file(file, gl_play_dir(d->get()->play()), a, b, i + k_1);
                return d->get()->ctl()->load(gl_path_str(file), fa, e);
            }
            if (!d->get()->ctl()->more())
                break;
        }
        r = 0x80000046;
    }
    return r;
}
