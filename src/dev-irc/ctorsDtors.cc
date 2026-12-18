/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN12M08046f20_12D1Ev=0x08067e04 _ZN9B08046f20D2Ev=0x080620a8 _ZN9S08046f20D2Ev=0x08046f20 _ZN9B08047cc8D2Ev=0x080619b0 _ZN9S08047cc8D2Ev=0x08047cc8 _ZN9B08047d14D2Ev=0x080619b0 _ZN9S08047d14D2Ev=0x08047d14 _ZN9B08047d60D2Ev=0x080619b0 _ZN9S08047d60D2Ev=0x08047d60 _ZN12M08048bd0_16D1Ev=0x08048b88 _ZN9B08048bd0D2Ev=0x080620a8 _ZN9S08048bd0D2Ev=0x08048bd0 _ZN12M08066f44_44D1Ev=0x08067e04 _ZN9B08066f44D2Ev=0x0806b99c _ZN9S08066f44D2Ev=0x08066f44 _ZN12M08066f80_44D1Ev=0x08067e04 _ZN9B08066f80D2Ev=0x0806b99c _ZN9S08066f80D2Ev=0x08066f80 _ZN9B08067084D2Ev=0x08066f80 _ZN9S08067084D2Ev=0x08067084 _ZN9B080697a8D2Ev=0x0806c82c _ZN9S080697a8D2Ev=0x080697a8 _ZN9B08069e7cD2Ev=0x0806b258 _ZN9S08069e7cD2Ev=0x08069e7c _ZN9B0806b97cD2Ev=0x0806b890 _ZN9S0806b97cD2Ev=0x0806b97c */

extern char s_0806f904_[] __asm__("s_0806f904");
extern char s_0806f91c_[] __asm__("s_0806f91c");
extern char s_0806f934_[] __asm__("s_0806f934");
extern char s_08071b9c_[] __asm__("s_08071b9c");
extern char s_08071d34_[] __asm__("s_08071d34");
extern char s_08072668_[] __asm__("s_08072668");
extern char s_08072694_[] __asm__("s_08072694");
extern char s_08072bd0_[] __asm__("s_08072bd0");
extern char s_08072c3c_[] __asm__("s_08072c3c");
extern char s_08073314_[] __asm__("s_08073314");
extern char s_080733f0_[] __asm__("s_080733f0");
void * FUN_080623f8_6547(void *, void *) __asm__("FUN_080623f8");
void * FUN_08066e40_6255(int) __asm__("FUN_08066e40");
void * FUN_080670a4_6546(void *) __asm__("FUN_080670a4");
void * FUN_08068e78_3083() __asm__("FUN_08068e78");
void * FUN_0806c7d8_6547(void *, void *) __asm__("FUN_0806c7d8");
void FUN_08048b88_894(void *) __asm__("FUN_08048b88");
void FUN_0806196c_2073(void *, int, int, int, int) __asm__("FUN_0806196c");
void FUN_080619b0_894(void *) __asm__("FUN_080619b0");
void FUN_08061c90_894(void *) __asm__("FUN_08061c90");
void FUN_080620a8_894(void *) __asm__("FUN_080620a8");
void FUN_08066f80_894(void *) __asm__("FUN_08066f80");
void FUN_08067e04_894(void *) __asm__("FUN_08067e04");
void FUN_08068f50_894(void *) __asm__("FUN_08068f50");
void FUN_08068f9c_894(void *) __asm__("FUN_08068f9c");
void FUN_08068ff0_894(void *) __asm__("FUN_08068ff0");
void FUN_080694e4_894(void *) __asm__("FUN_080694e4");
void FUN_08069908_894(void *) __asm__("FUN_08069908");
void FUN_0806a364_894(void *) __asm__("FUN_0806a364");
void FUN_0806a4d4_894(void *) __asm__("FUN_0806a4d4");
void FUN_0806b258_894(void *) __asm__("FUN_0806b258");
void FUN_0806b330_894(void *) __asm__("FUN_0806b330");
void FUN_0806b890_894(void *) __asm__("FUN_0806b890");
void FUN_0806b928_894(void *) __asm__("FUN_0806b928");
void FUN_0806bf44_894(void *) __asm__("FUN_0806bf44");
void FUN_0806bf58_894(void *) __asm__("FUN_0806bf58");
void FUN_0806bfd8_894(void *) __asm__("FUN_0806bfd8");
void FUN_0806bfe6_894(void *) __asm__("FUN_0806bfe6");
void FUN_0806c03c_894(void *) __asm__("FUN_0806c03c");
void FUN_0806c050_894(void *) __asm__("FUN_0806c050");
void FUN_0806c0a0_894(void *) __asm__("FUN_0806c0a0");
void FUN_0806c0f8_894(void *) __asm__("FUN_0806c0f8");
void FUN_0806c10c_894(void *) __asm__("FUN_0806c10c");
void FUN_0806c82c_894(void *) __asm__("FUN_0806c82c");
void FUN_0806d3b0_894(void *) __asm__("FUN_0806d3b0");

void f0804615c(void **p) __asm__("FUN_0804615c");
void f0804615c(void **p)
{
    if (*p)
        FUN_0806a4d4_894(*p);
}

void f08046228(void ***p, char b) __asm__("FUN_08046228");
void f08046228(void ***p, char b)
{
    char c = b;
    ((int (*)(void *, char *, int))**p)(p, &c, 1);
}

void f08046246(void ***p, char b) __asm__("FUN_08046246");
void f08046246(void ***p, char b)
{
    char c = b;
    ((int (*)(void *, char *, int))**p)(p, &c, 1);
}

struct M08046f20_12 {
    M08046f20_12();
    ~M08046f20_12();
};
struct B08046f20 {
    ~B08046f20();
};
struct S08046f20 : B08046f20 {
    const void *vp;
    char pad0[8];
    M08046f20_12 m12;
    ~S08046f20();
};
S08046f20::~S08046f20()
{
    vp = s_08071b9c_;
}

void f08046fc8(int *p, int b, int c, int d, int e, int f) __asm__("FUN_08046fc8");
void f08046fc8(int *p, int b, int c, int d, int e, int f)
{
    FUN_0806196c_2073(p, c, d, e, f);
    goto l;
l:
    p[5] = b;
    p[0] = (int)s_0806f904_;
}

void f08047004(int *p, int b, int c, int d, int e, int f) __asm__("FUN_08047004");
void f08047004(int *p, int b, int c, int d, int e, int f)
{
    FUN_0806196c_2073(p, c, d, e, f);
    goto l;
l:
    p[5] = b;
    p[0] = (int)s_0806f91c_;
}

void f08047040(int *p, int b, int c, int d, int e, int f) __asm__("FUN_08047040");
void f08047040(int *p, int b, int c, int d, int e, int f)
{
    FUN_0806196c_2073(p, c, d, e, f);
    goto l;
l:
    p[5] = b;
    p[0] = (int)s_0806f934_;
}

struct B08047cc8 {
    ~B08047cc8();
};
struct S08047cc8 : B08047cc8 {
    const void *vp;
    ~S08047cc8();
};
S08047cc8::~S08047cc8()
{
    vp = s_0806f904_;
}

void f08047ce8(void *p) __asm__("FUN_08047ce8");
void f08047ce8(void *p)
{
    *(const void **)p = s_0806f904_;
    FUN_080619b0_894(p);
    FUN_0806a364_894(p);
}

struct B08047d14 {
    ~B08047d14();
};
struct S08047d14 : B08047d14 {
    const void *vp;
    ~S08047d14();
};
S08047d14::~S08047d14()
{
    vp = s_0806f91c_;
}

void f08047d34(void *p) __asm__("FUN_08047d34");
void f08047d34(void *p)
{
    *(const void **)p = s_0806f91c_;
    FUN_080619b0_894(p);
    FUN_0806a364_894(p);
}

struct B08047d60 {
    ~B08047d60();
};
struct S08047d60 : B08047d60 {
    const void *vp;
    ~S08047d60();
};
S08047d60::~S08047d60()
{
    vp = s_0806f934_;
}

void f08047d80(void *p) __asm__("FUN_08047d80");
void f08047d80(void *p)
{
    *(const void **)p = s_0806f934_;
    FUN_080619b0_894(p);
    FUN_0806a364_894(p);
}

void f08048b88(void **p) __asm__("FUN_08048b88");
void f08048b88(void **p)
{
    if (p[2])
        FUN_0806a4d4_894(p[2]);
    p[2] = 0;
}

struct M08048bd0_16 {
    M08048bd0_16();
    ~M08048bd0_16();
};
struct B08048bd0 {
    ~B08048bd0();
};
struct S08048bd0 : B08048bd0 {
    const void *vp;
    char pad0[12];
    M08048bd0_16 m16;
    ~S08048bd0();
};
S08048bd0::~S08048bd0()
{
    vp = s_08071d34_;
}

void f08061d04(void **p) __asm__("FUN_08061d04");
void f08061d04(void **p)
{
    if (p[2])
        FUN_0806a4d4_894(p[2]);
    p[2] = 0;
}

void f08061d9c(int *p) __asm__("FUN_08061d9c");
void f08061d9c(int *p)
{
    FUN_08061c90_894(p);
    p[3] = 0;
}

void * f08063074(void *p, void *q) __asm__("FUN_08063074");
void * f08063074(void *p, void *q)
{
    if (p != q)
        FUN_080623f8_6547(p, q);
    return p;
}

void f08065774(char *p) __asm__("FUN_08065774");
void f08065774(char *p)
{
    *(const void **)p = s_08071b9c_;
    FUN_08067e04_894(p + 12);
    FUN_080620a8_894(p);
    FUN_0806a364_894(p);
}

void f08065b60(char *p) __asm__("FUN_08065b60");
void f08065b60(char *p)
{
    *(const void **)p = s_08071d34_;
    FUN_08048b88_894(p + 16);
    FUN_080620a8_894(p);
    FUN_0806a364_894(p);
}

struct M08066f44_44 {
    M08066f44_44();
    ~M08066f44_44();
};
struct B08066f44 {
    ~B08066f44();
};
struct S08066f44 : B08066f44 {
    const void *vp;
    char pad0[40];
    M08066f44_44 m44;
    ~S08066f44();
};
S08066f44::~S08066f44()
{
    vp = s_08072694_;
    FUN_0806b928_894(this);
}

struct M08066f80_44 {
    M08066f80_44();
    ~M08066f80_44();
};
struct B08066f80 {
    ~B08066f80();
};
struct S08066f80 : B08066f80 {
    const void *vp;
    char pad0[40];
    M08066f80_44 m44;
    ~S08066f80();
};
S08066f80::~S08066f80()
{
    vp = s_08072694_;
    FUN_0806b928_894(this);
}

void f08067058(void *p) __asm__("FUN_08067058");
void f08067058(void *p)
{
    *(const void **)p = s_08072668_;
    FUN_08066f80_894(p);
    FUN_0806a364_894(p);
}

struct B08067084 {
    ~B08067084();
};
struct S08067084 : B08067084 {
    const void *vp;
    ~S08067084();
};
S08067084::~S08067084()
{
    vp = s_08072668_;
}

void f08067664(void *, void **out) __asm__("FUN_08067664");
void f08067664(void *, void **out)
{
    *out = FUN_080670a4_6546(FUN_08066e40_6255(0));
}

void f08067690(void *, void **out) __asm__("FUN_08067690");
void f08067690(void *, void **out)
{
    *out = FUN_080670a4_6546(FUN_08066e40_6255(0));
}

void * f08068824(void *p, void *q) __asm__("FUN_08068824");
void * f08068824(void *p, void *q)
{
    if (p != q)
        FUN_0806c7d8_6547(p, q);
    return p;
}

int f08069278() __asm__("FUN_08069278");
int f08069278()
{
    void *q = FUN_08068e78_3083();
    if (q)
        FUN_08068ff0_894(q);
    return 0;
}

int f080692a0() __asm__("FUN_080692a0");
int f080692a0()
{
    void *q = FUN_08068e78_3083();
    if (q)
        FUN_08068f9c_894(q);
    return 0;
}

int f080692c8() __asm__("FUN_080692c8");
int f080692c8()
{
    void *q = FUN_08068e78_3083();
    if (q)
        FUN_08068f50_894(q);
    return 0;
}

void f08069514(int *p) __asm__("FUN_08069514");
void f08069514(int *p)
{
    FUN_080694e4_894(p);
    p[3] = 0;
}

struct B080697a8 {
    ~B080697a8();
};
struct S080697a8 : B080697a8 {
    const void *vp;
    ~S080697a8();
};
S080697a8::~S080697a8()
{
    vp = s_08072bd0_;
}

void f080697c8(void *p) __asm__("FUN_080697c8");
void f080697c8(void *p)
{
    *(const void **)p = s_08072bd0_;
    FUN_0806c82c_894(p);
    FUN_0806a364_894(p);
}

void f08069960(void **p) __asm__("FUN_08069960");
void f08069960(void **p)
{
    if (*p)
        FUN_08069908_894(*p);
}

struct B08069e7c {
    ~B08069e7c();
};
struct S08069e7c : B08069e7c {
    const void *vp;
    ~S08069e7c();
};
S08069e7c::~S08069e7c()
{
    vp = s_08072c3c_;
}

void f08069e9c(void *p) __asm__("FUN_08069e9c");
void f08069e9c(void *p)
{
    *(const void **)p = s_08072c3c_;
    FUN_0806b258_894(p);
    FUN_0806a364_894(p);
}

void f0806b950(void *p) __asm__("FUN_0806b950");
void f0806b950(void *p)
{
    *(const void **)p = s_08073314_;
    FUN_0806b890_894(p);
    FUN_0806a364_894(p);
}

struct B0806b97c {
    ~B0806b97c();
};
struct S0806b97c : B0806b97c {
    const void *vp;
    ~S0806b97c();
};
S0806b97c::~S0806b97c()
{
    vp = s_08073314_;
}

void f0806bda4(void **p) __asm__("FUN_0806bda4");
void f0806bda4(void **p)
{
    if (p[2])
        FUN_0806a4d4_894(p[2]);
    p[2] = 0;
}

void f0806bf58(int *p) __asm__("FUN_0806bf58");
void f0806bf58(int *p)
{
    void (*g)(void *) = FUN_0806bf44_894;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    g((char *)p + 12);
}

void f0806bff4(int *p, int b) __asm__("FUN_0806bff4");
void f0806bff4(int *p, int b)
{
    void (*g)(void *) = FUN_0806bfe6_894;
    FUN_0806bf58_894(p);
    p[5] = b;
    g((char *)p + 24);
}

void f0806c050(int *p) __asm__("FUN_0806c050");
void f0806c050(int *p)
{
    void (*g)(void *) = FUN_0806c03c_894;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    g((char *)p + 12);
}

void f0806c0b0(int *p, int b) __asm__("FUN_0806c0b0");
void f0806c0b0(int *p, int b)
{
    void (*g)(void *) = FUN_0806c0a0_894;
    FUN_0806c050_894(p);
    p[5] = b;
    g((char *)p + 24);
}

void f0806c10c(int *p) __asm__("FUN_0806c10c");
void f0806c10c(int *p)
{
    void (*g)(void *) = FUN_0806c0f8_894;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    g((char *)p + 12);
}

void f0806c12c(int *p, int b) __asm__("FUN_0806c12c");
void f0806c12c(int *p, int b)
{
    void (*g)(void *) = FUN_0806bfd8_894;
    FUN_0806c10c_894(p);
    p[5] = b;
    g((char *)p + 24);
}

void f0806c5b8(void *p) __asm__("FUN_0806c5b8");
void f0806c5b8(void *p)
{
    *(const void **)p = s_080733f0_;
    FUN_0806b330_894(p);
    FUN_0806a364_894(p);
}

void f0806c878(int *p) __asm__("FUN_0806c878");
void f0806c878(int *p)
{
    FUN_080694e4_894(p);
    p[3] = 0;
}

void f0806d3cc(int *p) __asm__("FUN_0806d3cc");
void f0806d3cc(int *p)
{
    void (*g)(void *) = FUN_0806d3b0_894;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    g((char *)p + 12);
}
