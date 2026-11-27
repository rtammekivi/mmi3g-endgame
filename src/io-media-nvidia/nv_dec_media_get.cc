/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gh_E90 {
    int type;
};
struct gh_E16;
struct gh_E8;
struct gh_E40 {
    int d[10];
    gh_E40();
};
__asm__(".set _ZN6gh_E40C1Ev, FUN_08206a40");

int gh_put90(void *q, const gh_E90 *v, int timeout) __asm__("FUN_081fd6e0");
int gh_put16(void *q, const gh_E16 *v, int timeout) __asm__("FUN_081fd7c0");
void gh_flush16(void *q) __asm__("FUN_081fd8a0");
int gh_put8(void *q, const gh_E8 *v, int timeout) __asm__("FUN_081fd940");
void gh_flush8(void *q) __asm__("FUN_081fda00");
int gh_put40(void *q, const gh_E40 *v, int timeout) __asm__("FUN_081fdaa0");
int gh_get40(void *q, gh_E40 *v, int timeout) __asm__("FUN_081fca40");
void gh_flush40(void *q) __asm__("FUN_081fcd20");
void gh_attach(void *o, int b) __asm__("FUN_08205d40");
void gh_f9a40(void *p) __asm__("FUN_081f9a40");
void gh_fa3a0(void *p) __asm__("FUN_081fa3a0");
void gh_fad00(void *p) __asm__("FUN_081fad00");

struct gh_Sink {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual int locate(int a, int *base, int *x);
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual int release(int h);
};

struct gh_Reader {
    virtual void r0();
    virtual void r1();
    virtual void r2();
    virtual void r3();
    virtual void r4();
    virtual int read(int a, unsigned sec, int b);
};

struct gh_Loc;
struct gh_LocVt {
    void *r[7];
    int (*locate)(gh_Loc *l, int a, int *base, int *x);
};
struct gh_Loc {
    gh_LocVt *vt;
};

struct gh_B0 {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual gh_Sink *get();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void *attach_target();
};

struct gh_Base4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void kick();
};

struct gh_Dec : gh_B0, gh_Base4 {
    char pad[64];
    char q16[48];
    char q8[48];
    char q40[48];
    char q90[48];
    int f108;
    gh_Reader *reader;
    int put_q90(const gh_E90 *v) __asm__("FUN_081fb580");
    int put_q16(const gh_E16 *v);
    int flush_q16();
    int put_q8(const gh_E8 *v);
    int flush_q8();
    int put_q40(const gh_E40 *v);
    int drain_q40() __asm__("FUN_081fb6e0");
    int attach_if(int r, int b) __asm__("FUN_081fb780");
    int read_sector(int a, long long pos, int s0, int b, int *len) __asm__("FUN_081fb7c0");
};

int gh_get_108(char *p)
{
    return *(int *)(p + 0x108);
}

int gh_get_10c(char *p)
{
    return *(int *)(p + 0x10c);
}

void *gh_get_110a(char *p)
{
    return p + 0x110;
}

void *gh_get_110b(char *p)
{
    return p + 0x110;
}

void *gh_get_1f4a(char *p)
{
    return p + 0x1f4;
}

void *gh_get_1f4b(char *p)
{
    return p + 0x1f4;
}

void *gh_get_16140a(char *p)
{
    return p + 0x16140;
}

void *gh_get_16140b(char *p)
{
    return p + 0x16140;
}

void *gh_get_16538a(char *p)
{
    return p + 0x16538;
}

void *gh_get_16538b(char *p)
{
    return p + 0x16538;
}

void *gh_get_167a0a(char *p)
{
    return p + 0x167a0;
}

void *gh_get_167a0b(char *p)
{
    return p + 0x167a0;
}

void gh_thk68_f9a40(char *p)
{
    gh_f9a40(p - 68);
}

void gh_thk4_f9a40(char *p)
{
    gh_f9a40(p - 4);
}

void gh_thk68_fa3a0(char *p)
{
    gh_fa3a0(p - 68);
}

void gh_thk4_fa3a0(char *p)
{
    gh_fa3a0(p - 4);
}

void gh_thk4_fad00(char *p)
{
    gh_fad00(p - 4);
}

int gh_read_sector_thk(char *p, int a, long long pos, int s0, int b, int *len) __asm__("FUN_081fba60");
int gh_read_sector_thk(char *p, int a, long long pos, int s0, int b, int *len)
{
    return ((gh_Dec *)(p - 68))->read_sector(a, pos, s0, b, len);
}
