/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/srv_drivehandler/hb */
/* asmtree-syms: __movstrSI12_i4=0x08074460 _ZN9S0806a710C1ERK9T0806a710RKi=0x0806a710 _ZN9S08048918C1Eiiii=0x08048918 _ZN9M08048918C1Ei=0x08048b1c _ZN9S080672d8C1Ev=0x080672d8 _ZN9R0804688cC1Ev=0x080589c8 _ZN9R0804688c4initEv=0x08045698 _Z4make=0x0804688c _ZN9S0806b064aSERKS_=0x0806b064 _ZN9V0805b324C1Eiii=0x0805b324 _ZN9V0805b324C1Eii=0x0805b33e _ZN9V0805b324C1ERKS_=0x0805b35a _ZN9P080480683putERK9I08048068=0x08047ce2 _ZN9S0804c364C1Esi=0x0804c364 _ZN9S0805a794C1Ev=0x0805a794 _ZN9X080711d83setERK9V080711d8=0x080711d8 _ZNK9S0804c364eqERKS_=0x0804c300 _ZN9B08048630C2Ev=0x08058d68 _ZTV9S08048630=0x08075ff4 _ZN9S08048630C1Esi=0x08048630 _ZNK9S0804c938eqERKS_=0x0804c938 _ZN9CHBStringC1EPKc=0x08050088 _ZN9CHBStringD1Ev=0x0804fd4c */
#include "CHBString.h"
extern "C" {
void pthread_exit(void *value);
void abort() __attribute__((noreturn));
struct stat { int a; int b; int size; char pad[60]; };
int stat(const char *path, struct stat *st);
unsigned delay(unsigned ms);
void *memcpy(void *d, const void *s, unsigned n);
}

extern const char path08045880[] __asm__("s_0807592c");
int size08045880() __asm__("FUN_08045880");
int size08045880()
{
    struct stat st;
    if (stat(path08045880, &st) == -1)
        return -1;
    return st.size;
}

struct R0804688c {
    R0804688c();
    void init();
    char m[16];
};
R0804688c make0804688c() __asm__("FUN_0804688c");
R0804688c make0804688c()
{
    R0804688c r;
    r.init();
    return r;
}

void wait0805710c(unsigned ms) __asm__("FUN_0805710c");
void wait0805710c(unsigned ms)
{
    while (ms)
        ms = delay(ms);
}

int *find080577b0(void *list) __asm__("FUN_080577b0");
struct L0805c130 { int m[3]; void *list; };
bool differs0805c130(int v, L0805c130 *l) __asm__("FUN_0805c130");
bool differs0805c130(int v, L0805c130 *l)
{
    return v != *find080577b0(l->list);
}

bool empty0805c108(L0805c130 *l) __asm__("FUN_0805c108");
bool empty0805c108(L0805c130 *l)
{
    int *p = find080577b0(l->list);
    return !p || !*p;
}

struct V0805dda8 { unsigned count; };
const int &at0804b394(V0805dda8 *v, unsigned i) __asm__("FUN_0804b394");
extern const int zero08077fd4 __asm__("d_08077fd4");
int get0805dda8(V0805dda8 *v, unsigned i) __asm__("FUN_0805dda8");
int get0805dda8(V0805dda8 *v, unsigned i)
{
    if (i < v->count)
        return at0804b394(v, i);
    return zero08077fd4;
}

struct T0806b064 { int m[3]; };
struct S0806b064 {
    T0806b064 t;
    int v;
    S0806b064 &operator=(const S0806b064 &o);
};
S0806b064 &S0806b064::operator=(const S0806b064 &o)
{
    if (this != &o) {
        t = o.t;
        v = o.v;
    }
    return *this;
}

void copy0806cad4(char *d, const char *s) __asm__("FUN_0806cad4");
void copy0806cad4(char *d, const char *s)
{
    char a = s[0];
    char b = s[1];
    d[0] = a;
    d[1] = b;
    memcpy(d + 4, s + 4, 40);
}

struct K0805963c { int m0; int m4; int m8; };
bool valid08059380(int *p) __asm__("FUN_08059380");
bool valid0805963c(K0805963c *k) __asm__("FUN_0805963c");
bool valid0805963c(K0805963c *k)
{
    if (k->m8 == -1)
        return k->m4 != -1;
    return valid08059380(&k->m8);
}

extern int current0804566c __asm__("d_0807f4dc");
int set0804566c(int v) __asm__("FUN_0804566c");
int set0804566c(int v)
{
    int f = current0804566c == 0 || v == 0;
    if (f) {
        current0804566c = v;
        return 1;
    }
    return 0;
}

struct N0805d474 { int m0; int m4; N0805d474 *next; };
struct Q0805d474 { N0805d474 *head; void *tail; int count; };
N0805d474 *pop0805d474(Q0805d474 *q) __asm__("FUN_0805d474");
N0805d474 *pop0805d474(Q0805d474 *q)
{
    N0805d474 *p = q->head;
    if (p) {
        q->head = p->next;
        p->next = 0;
        if (--q->count == 0)
            q->tail = q;
    }
    return p;
}

void stop08057418(int code) __asm__("FUN_08057418");
void exit0805790c() __asm__("FUN_0805790c");

void exit0805790c()
{
    stop08057418(0);
    pthread_exit(0);
    abort();
}

struct T0806a710 { int m[3]; };
struct S0806a710 {
    T0806a710 t;
    int v;
    S0806a710(const T0806a710 &a, const int &b);
};
S0806a710::S0806a710(const T0806a710 &a, const int &b) : t(a), v(b)
{
}

int get08058394() __asm__("FUN_08058394");
void fail08056514(int a, int b, int c) __asm__("FUN_08056514") __attribute__((noreturn));
void fail08058d44(int a, int b) __asm__("FUN_08058d44");
void fail08058d44(int a, int b)
{
    fail08056514(a, get08058394(), b);
}

struct M08048918 { M08048918(int v); int m; };
struct S08048918 {
    int a, b, c, d;
    M08048918 m;
    S08048918(int a, int b, int c, int d);
};
S08048918::S08048918(int a, int b, int c, int d) : a(a), b(b), c(c), d(d), m(c)
{
}

char *ctx0805781c() __asm__("FUN_0805781c");
extern char default0805a6a4[] __asm__("d_08080718");
char *get0805a6a4() __asm__("FUN_0805a6a4");
char *get0805a6a4()
{
    char *p = ctx0805781c();
    if (p)
        return p + 0x94;
    return default0805a6a4;
}

extern int value0807fbe0 __asm__("d_0807fbe0");
extern int value0807fbdc __asm__("d_0807fbdc");
int select0806d5e0(int which) __asm__("FUN_0806d5e0");
int select0806d5e0(int which)
{
    if (which == 1)
        return value0807fbe0;
    return value0807fbdc;
}

unsigned align08056114(unsigned p) __asm__("FUN_08056114");
unsigned align08056114(unsigned p)
{
    unsigned r = p & 3;
    if (r)
        return p - r + 4;
    return p;
}

struct S080672d8 {
    CHBString s;
    char b;
    int c;
    int d;
    S080672d8();
};
S080672d8::S080672d8() : b(0), c(0), d(0)
{
}
struct V0805b324 {
    short major;
    short minor;
    short patch;
    V0805b324(int a, int b, int c);
    V0805b324(int a, int b);
    V0805b324(const V0805b324 &o);
};

V0805b324::V0805b324(int a, int b, int c)
{
    major = a;
    minor = b;
    patch = c;
}

V0805b324::V0805b324(int a, int b)
{
    major = a;
    minor = b;
    patch = 0;
}

V0805b324::V0805b324(const V0805b324 &o)
{
    major = o.major;
    minor = o.minor;
    patch = o.patch;
}

struct S0804c364 {
    int id;
    short s;
    S0804c364(short s, int id);
    bool operator==(const S0804c364 &o) const;
};
S0804c364::S0804c364(short a, int b)
{
    s = a;
    id = b;
    if (a == 0x7fff)
        id = -1;
    if (b < 0)
        s = 0x7fff;
}
bool S0804c364::operator==(const S0804c364 &o) const
{
    return (unsigned short)s == (unsigned short)o.s && id == o.id;
}

struct A08048068;
struct B08048068 { int m[4]; int m16; };
struct I08048068 { int v; I08048068(int x) : v(x) {} };
struct P08048068 { int put(const I08048068 &v); };
P08048068 *get08048004(B08048068 *b, A08048068 *a) __asm__("FUN_08048004");
void f08048068(A08048068 *a, B08048068 *b) __asm__("FUN_08048068");
void f08048068(A08048068 *a, B08048068 *b)
{
    get08048004(b, a)->put(b->m16);
}

struct E080521d4 { unsigned char type; int value; };
void f0805160c(void *x, E080521d4 *e) __asm__("FUN_0805160c");
void f08051ff0(void *x, int type, int value) __asm__("FUN_08051ff0");
void f080521d4(void *x, E080521d4 *e) __asm__("FUN_080521d4");
void f080521d4(void *x, E080521d4 *e)
{
    if (e->type == 9)
        f0805160c(x, e);
    else
        f08051ff0(x, e->type, e->value);
}

void *get08053b00() __asm__("FUN_08053b00");
inline void *instance08053fe8() { return get08053b00(); }
int put08053fac(void *p, int v, const unsigned &w) __asm__("FUN_08053fac");
void f08053fe8(int v) __asm__("FUN_08053fe8");
void f08053fe8(int v)
{
    void *p = get08053b00();
    put08053fac(p, v, v);
}

char *ctx0805781c() __asm__("FUN_0805781c");
void close0805a2ec(char *p) __asm__("FUN_0805a2ec");
void exit0805790c() __asm__("FUN_0805790c");
void fail0805a508() __asm__("FUN_0805a508");
void fail0805a508()
{
    char *p = ctx0805781c();
    if (p) {
        *(int *)(p + 0xf8) = 1;
        close0805a2ec(p);
        exit0805790c();
    }
    abort();
}

struct S0805a794 {
    int a;
    int b;
    float c;
    CHBString s1;
    CHBString s2;
    CHBString s3;
    S0805a794();
};
S0805a794::S0805a794() : a(-1), b(0), c(0)
{
}

struct L0806f0cc { unsigned count; int pad; char e[1][48]; };
void *at0806f0cc(L0806f0cc **pl, unsigned i) __asm__("FUN_0806f0cc");
void *at0806f0cc(L0806f0cc **pl, unsigned i)
{
    L0806f0cc *l = *pl;
    if (l && i < l->count)
        return l->e[i];
    return 0;
}

struct V080711d8 { short a, b, c; };
struct X080711d8 {
    char pad[48];
    short m48;
    short m50;
    short m52;
    void set(const V080711d8 &s);
};
void X080711d8::set(const V080711d8 &s)
{
    m48 = s.a;
    m50 = s.b;
    m52 = s.c;
}

void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c");

struct S0804c938 {
    int id;
    short s;
    bool operator==(const S0804c938 &o) const;
};
bool S0804c938::operator==(const S0804c938 &o) const
{
    return (unsigned short)s == (unsigned short)o.s && id == o.id;
}

int get08059818() __asm__("FUN_08059818");
void reg0804dbc4(int *v) __asm__("FUN_0804dbc4");
int handler0804dc20() __asm__("FUN_0804dc20");
extern int (*hook0807fad0)() __asm__("d_0807fad0");
int init0804dbe0() __asm__("FUN_0804dbe0");
int init0804dbe0()
{
    int v = 0xffff0000 | get08059818();
    reg0804dbc4(&v);
    hook0807fad0 = handler0804dc20;
    return 1;
}

struct T0805835c { int m[3]; };
extern const T0805835c args0805835c __asm__("d_0807775c");
int run0805724c(T0805835c *t, int a, int b, int c) __asm__("FUN_0805724c");
bool run0805835c() __asm__("FUN_0805835c");
bool run0805835c()
{
    T0805835c t = args0805835c;
    return run0805724c(&t, 3, 0, 2) != -1;
}

extern const char file0805ec84[] __asm__("s_08078390");
int run0805eb48(void *p) __asm__("FUN_0805eb48");
int run0805ec84(void *p) __asm__("FUN_0805ec84");
int run0805ec84(void *p)
{
    int r = -1;
    if (!p)
        hbAssertFailed(119, file0805ec84);
    else
        r = run0805eb48(p);
    return r;
}

extern const char file08071468[] __asm__("s_0807dbd8");
int eq0804c938(const char *a, const char *b) __asm__("FUN_0804c938");
void check08071468(char *x, char *y) __asm__("FUN_08071468");
void check08071468(char *x, char *y)
{
    if (!eq0804c938(y + 28, x + 52))
        hbAssertFailed(63, file08071468);
}

void set080481ec(void *x, const CHBString &s) __asm__("FUN_080481ec");
void set08048208(void *x, const char *s) __asm__("FUN_08048208");
void set08048208(void *x, const char *s)
{
    if (s) {
        CHBString t(s);
        set080481ec(x, t);
    }
}

struct B08048630 {
    B08048630();
    virtual ~B08048630();
};
struct S08048630 : B08048630 {
    short s;
    int c;
    S08048630(short b, int c);
    virtual ~S08048630();
};
S08048630::S08048630(short b, int c) : s(b), c(c)
{
}
