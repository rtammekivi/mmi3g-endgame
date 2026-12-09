/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvHmsf {
    unsigned char h;
    unsigned char m;
    unsigned char s;
    unsigned char f;
    NvHmsf();
    NvHmsf(const NvHmsf &o);
    NvHmsf &Set(unsigned char h, unsigned char m, unsigned char s, unsigned char f);
};

struct gl_Out {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8(int n, int a, int b, const NvHmsf &t, int d, int e);
    virtual void v9(int n, NvHmsf a, NvHmsf b, NvHmsf c, int d, int e);
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13(int a, int b, int c, int d);
};

struct gl_Obj {
    virtual void v0();
    virtual void v1();
    virtual gl_Out *v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual int v6();
};

int gl_cnv_a(int v) __asm__("FUN_08202de0");
int gl_cnv_b(int v, int n) __asm__("FUN_082032c0");
int gl_cnv_c(int v, int n) __asm__("FUN_08203200");
int gl_cnv_d(int v, int n) __asm__("FUN_08201360");
int gl_cnv_e(int v, int n) __asm__("FUN_08203280");

struct gl_Play {
    virtual void v0();
    virtual void v1();
    virtual gl_Obj *v2();
    char pad4[0x1d4];
    int n;
    int a;
    int b;
    int d;
    int e;
    char pad1ec[12];
    NvHmsf t;
    char pad1fc[24];
    int w0;
    int w1;
    int c;
    int w3;
    void select(int n) __asm__("FUN_08206160");
};

void gl_Play::select(int arg)
{
    int a, b, c, d, e;
    if (arg) {
        a = gl_cnv_a(v2()->v6());
        b = gl_cnv_b(v2()->v6(), arg);
        c = gl_cnv_c(v2()->v6(), arg);
        d = gl_cnv_d(v2()->v6(), arg);
        e = gl_cnv_e(v2()->v6(), arg);
    } else {
        a = gl_cnv_a(v2()->v6());
        b = 0;
        c = 1;
        d = 0;
        e = 0;
    }
    if (arg != n || a != this->a || b != this->b || d != this->d || e != this->e) {
        n = arg;
        this->a = a;
        this->b = b;
        this->d = d;
        this->e = e;
        t.Set(0, 0, 0, 0);
        v2()->v2()->v9(0, NvHmsf(), NvHmsf(), NvHmsf(), 0, 0);
        v2()->v2()->v8(n, this->a, this->b, t, this->d, this->e);
    }
    if (c != this->c) {
        this->c = c;
        v2()->v2()->v13(w0, w1, this->c, w3);
    }
}

__asm__(".set _ZN6NvHmsfC1Ev, FUN_08112da0\n"
        ".set _ZN6NvHmsf3SetEhhhh, FUN_08112e80");
