/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memcpy=0x0804524c strcpy=0x08044fb8 */
extern "C" void *memcpy(void *d, const void *s, unsigned int n);
extern "C" char *strcpy(char *d, const char *s);

struct NvHmsf {
    unsigned char h;
    unsigned char m;
    unsigned char s;
    unsigned char f;
    NvHmsf();
    NvHmsf &operator=(const NvHmsf &o) { memcpy(this, &o, 4); return *this; }
    bool operator!=(const NvHmsf &o) const;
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
    virtual void v9(int n, const NvHmsf &a, const NvHmsf &b, const NvHmsf &c, int d, int e);
    virtual void v10(const NvHmsf &t);
    virtual void v11(int a, int b);
    virtual void v12();
    virtual void v13(int a, int b, int c, int d);
    virtual void v14();
    virtual void v15();
    virtual void v16(int a, int b, int c, int d);
    virtual void v17();
    virtual void v18(int v);
};

struct gl_Obj {
    virtual void v0();
    virtual void v1();
    virtual gl_Out *v2();
};

void gl_dec_mode(void *p, bool on) __asm__("FUN_08261340");
void gl_out_mode(void *p, bool on) __asm__("FUN_08267120");

struct gl_Play {
    virtual void v0();
    virtual void v1();
    virtual gl_Obj *v2();
    char pad4[0x1d0];
    int mode;
    int n;
    int a;
    int b;
    int d;
    int e;
    int k0;
    int k1;
    int k2;
    NvHmsf t;
    int x;
    NvHmsf p1;
    NvHmsf p2;
    NvHmsf p3;
    long y;
    int z;
    int w0;
    int w1;
    int w2;
    int w3;
    int q0;
    int q1;
    int q2;
    int q3;
    char s1[0x19];
    char s2[0x20];

    void set_time(const NvHmsf &v) __asm__("FUN_082063c0");
    void set_start(const NvHmsf &v) __asm__("FUN_082064c0");
    void set_range(int x, const NvHmsf &a, const NvHmsf &b, const NvHmsf &c, int y, int z) __asm__("FUN_08206540");
    void set_k0(int v) __asm__("FUN_08206660");
    void set_k1(int v) __asm__("FUN_082066a0");
    void set_k2(int v) __asm__("FUN_082066e0");
    int get_mode() __asm__("FUN_08206720");
    void set_mode(int v) __asm__("FUN_08206740");
    void set_w0(int v) __asm__("FUN_082067c0");
    void set_w1(int v) __asm__("FUN_08206820");
    void set_w3(int v) __asm__("FUN_08206880");
    void set_q0(int v) __asm__("FUN_082068e0");
    void set_q(int a, int b, int c, int d) __asm__("FUN_08206920");
    void set_s1(const char *s) __asm__("FUN_082069a0");
    char *get_s1() __asm__("FUN_082069c0");
    void set_s2(const char *s) __asm__("FUN_082069e0");
    char *get_s2() __asm__("FUN_08206a00");
};



void gl_Play::set_range(int x, const NvHmsf &a, const NvHmsf &b, const NvHmsf &c, int y, int z)
{
    if (x != this->x || a != p1 || b != p2 || c != p3 || y != this->y || z != this->z) {
        this->x = x;
        p1 = a;
        p2 = b;
        p3 = c;
        this->y = y;
        this->z = z;
        if (this->x)
            v2()->v2()->v9(this->x, p1, p2, p3, this->y, this->z);
    }
}















void gl_nop_a() __asm__("FUN_08206a20");

void gl_nop_b() __asm__("FUN_08206a40");

void gl_store(int *p, int v) __asm__("FUN_08206a60");

__asm__(".set _ZN6NvHmsfC1Ev, FUN_08112da0\n"
        ".set _ZNK6NvHmsfneERKS_, FUN_08113000");
