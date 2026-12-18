/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/srv_drivehandler/hb */
/* asmtree-syms: __movstrSI12_i4=0x08074460 _ZN9S0806a710C1ERK9T0806a710RKi=0x0806a710 _ZN9S08048918C1Eiiii=0x08048918 _ZN9M08048918C1Ei=0x08048b1c _ZN9S080672d8C1Ev=0x080672d8 _ZN9R0804688cC1Ev=0x080589c8 _ZN9R0804688c4initEv=0x08045698 _Z4make=0x0804688c _ZN9S0806b064aSERKS_=0x0806b064 _ZN9V0805b324C1Eiii=0x0805b324 _ZN9V0805b324C1Eii=0x0805b33e _ZN9V0805b324C1ERKS_=0x0805b35a _ZN9P080480683putERK9I08048068=0x08047ce2 _ZN9S0804c364C1Esi=0x0804c364 _ZN9S0805a794C1Ev=0x0805a794 _ZN9X080711d83setERK9V080711d8=0x080711d8 _ZNK9S0804c364eqERKS_=0x0804c300 _ZN9B08048630C2Ev=0x08058d68 _ZTV9S08048630=0x08075ff4 _ZN9S08048630C1Esi=0x08048630 _ZNK9S0804c938eqERKS_=0x0804c938 _ZN9CHBStringC1EPKc=0x08050088 _ZN9CHBStringD1Ev=0x0804fd4c _ZN9T08049064C1Ev=0x08049038 _ZN9T08049064D1Ev=0x08049138 _ZN9T08062664C1Ei=0x08065554 _ZN9T08062664D1Ev=0x080653d8 _ZN9T080709d0C1Ei=0x08070aa0 _ZN9T080709d0D1Ev=0x08070ad4 _ZN9V08071200C1Eiii=0x0805b324 _ZNK9S080712004getVEv=0x08071200 _ZN9T08045488C1Eiii=0x08048970 _ZN9T08045488D1Ev=0x08048a00 _ZN9T08045444C1Eiii=0x08047704 _ZN9T08045444D1Ev=0x080471fc _ZN9E08044a98D1Ev=0x0804e0bc _ZN9B080672fcaSERKS_=0x080457b0 _ZN9A080672fcaSERKS_=0x080672fc _ZN9L0805d3f65clearEv=0x0805d3f6 _ZN9P0805b1483runEv=0x0805b148 _ZN9P080543b0aSEPv=0x080543b0 _ZN9R080468b8C1ERK9S080468b8=0x08058bac _ZN9S0805e7b0D1Ev=0x0805e7b0 _ZN9M0805e7b0D1Ev=0x080583c4 _ZN9L080525c8D1Ev=0x080525a0 _ZdlPv=0x08054dcc _ZN9S08058b64C1Ev=0x08058b64 _ZN9C0804afbcC1ERKS_=0x0804afbc _ZN9S0804afbcC1ERKS_=0x0804c9ca _ZN9C080536d8C1Eii=0x080536d8 _ZN9C08058b182atEi=0x08058b18 _ZTV9L0805986c=0x08077a3c _ZN9L0805986cC1Ev=0x0805986c _ZN9L0805986cD2Ev=0x080598cc _ZN9L0805986cD1Ev=0x08059918 _ZN9L0805986cD0Ev=0x08059964 _ZN9E08044924C1ERK9V08044924=0x0804e088 _Znwj=0x080550a0 _ZN9X080486f4C1Eti=0x0805b8ac _ZN9S080486f45spawnEi=0x080486f4 str08076d20=0x08076d20 str08076d24=0x08076d24 str08076d28=0x08076d28 str08076d2c=0x08076d2c str08076d30=0x08076d30 str08076d34=0x08076d34 _ZN9T080454c8C1Eiiiii=0x0804df48 _ZN9T080454c8D1Ev=0x0804dff8 _ZN9P08053b00C1Ev=0x08053aec _ZN9K08072454C1Eiii=0x08071a54 */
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

extern "C" {
int sem_wait(void *sem);
int pthread_mutex_destroy(void *m);
int TimerDestroy(int id);
}
void hbError(int a, int b, const char *msg) __asm__("FUN_08058ce8");
void hbError2(int a, int b, int err, const char *msg) __asm__("FUN_080564c0");
int hbErrno() __asm__("FUN_08058394");

struct T08049064 {
    T08049064();
    ~T08049064();
    int m[2];
};
int use0804948c(T08049064 *t, void *x) __asm__("FUN_0804948c");
int f08049064(void *x) __asm__("FUN_08049064");
int f08049064(void *x)
{
    T08049064 t;
    return use0804948c(&t, x);
}

struct X0804ebd8 {
    virtual ~X0804ebd8();
    int m[3];
    int m16;
};
extern char reg08080604[] __asm__("d_08080604");
int add0804e4dc(void *reg, X0804ebd8 *x, int v, int z) __asm__("FUN_0804e4dc");
void f0804ebd8(X0804ebd8 *x) __asm__("FUN_0804ebd8");
void f0804ebd8(X0804ebd8 *x)
{
    if (!add0804e4dc(reg08080604, x, x->m16, 0))
        delete x;
}

extern const char msg08055238[] __asm__("s_080771ac");
int open08055210() __asm__("FUN_08055210");
void f08055238(int *fd) __asm__("FUN_08055238");
void f08055238(int *fd)
{
    int v = open08055210();
    *fd = v;
    if (v == -1)
        hbError(0, 4, msg08055238);
}

extern const char msg08055274[] __asm__("s_080771c8");
void f08055274(int *t) __asm__("FUN_08055274");
void f08055274(int *t)
{
    if (*t != -1 && TimerDestroy(*t) != -1)
        hbError(0, 4, msg08055274);
}

struct S08056444 { int m0; char sem[16]; };
bool f08056444(S08056444 *s) __asm__("FUN_08056444");
bool f08056444(S08056444 *s)
{
    int r;
    do {
        r = sem_wait(s->sem);
        if (r)
            r = hbErrno();
    } while (r == 4);
    return r == 0;
}

extern const char msg080565cc[] __asm__("s_08077574");
struct S080565cc { int m0; int m4; int m8; char mutex[8]; };
void f080565cc(S080565cc *s) __asm__("FUN_080565cc");
void f080565cc(S080565cc *s)
{
    int r = pthread_mutex_destroy(s->mutex);
    if (r)
        hbError2(0, 4, r, msg080565cc);
    s->m4 = 0;
}

struct F0805a8dc { int m[6]; float f; };
int cmp0805a8dc(const F0805a8dc *a, const F0805a8dc *b) __asm__("FUN_0805a8dc");
int cmp0805a8dc(const F0805a8dc *a, const F0805a8dc *b)
{
    int r = 0;
    if (a->f > b->f)
        r = -1;
    else if (b->f > a->f)
        r = 1;
    return r;
}

struct S0805d104 { int m[4]; int m16; int m20; int m24; int m28; };
int get08055f80(int v) __asm__("FUN_08055f80");
bool f0805d104(S0805d104 *s) __asm__("FUN_0805d104");
bool f0805d104(S0805d104 *s)
{
    if (s->m16 == 0x7fffffff)
        s->m16 = get08055f80(s->m28);
    return s->m16 != 0x7fffffff;
}

struct T08062664 {
    T08062664(int c);
    ~T08062664();
    char m[68];
};
void run08059e1c(void *x, void *t) __asm__("FUN_08059e1c");
void f08062664(int *c, void *x) __asm__("FUN_08062664");
void f08062664(int *c, void *x)
{
    T08062664 t(*c);
    run08059e1c(x, &t);
}

struct T080709d0 {
    T080709d0(int c);
    ~T080709d0();
    char m[16];
};
void f080709d0(int *c, void *x) __asm__("FUN_080709d0");
void f080709d0(int *c, void *x)
{
    T080709d0 t(*c);
    run08059e1c(x, &t);
}

struct S0806ca70 { char a; char b; int m[10]; };
void f0806ca70(S0806ca70 *s) __asm__("FUN_0806ca70");
void f0806ca70(S0806ca70 *s)
{
    s->a = 0;
    s->b = 0;
    for (unsigned char i = 0; i <= 9; i++)
        s->m[i] = 0;
}

struct V08071200 {
    V08071200(int a, int b, int c);
    short a, b, c;
};
struct S08071200 {
    char pad[48];
    unsigned short a, b, c;
    V08071200 getV() const;
};
V08071200 S08071200::getV() const
{
    return V08071200(a, b, c);
}

int indexOf0804d268(void *map, const int &key) __asm__("FUN_0804d268");
int *at0804cc5c(void *map, int i) __asm__("FUN_0804cc5c");
int f0804d2ac(char *x, int key) __asm__("FUN_0804d2ac");
int f0804d2ac(char *x, int key)
{
    int i = indexOf0804d268(x + 116, key);
    if (i != -1)
        i = at0804cc5c(x + 116, i)[1];
    return i;
}

extern const unsigned crcTable0805535c[256] __asm__("d_0807f698");
unsigned crc08055328(const char *p, int n) __asm__("FUN_08055328");
unsigned crc08055328(const char *p, int n)
{
    unsigned c = 0xffffffff;
    if (p) {
        if (n) {
            do
                c = crcTable0805535c[(*p++ ^ c) & 0xff] ^ (c >> 8);
            while (--n);
        }
    }
    return ~c;
}

struct Q0805d49a { void *head; void *tail; int count; };
void swap0805d49a(Q0805d49a *a, Q0805d49a *b) __asm__("FUN_0805d49a");
void swap0805d49a(Q0805d49a *a, Q0805d49a *b)
{
    void *h = a->head, *t = a->tail;
    int n = a->count;
    a->head = b->head;
    a->tail = b->tail;
    a->count = b->count;
    if (!a->count)
        a->tail = a;
    b->head = h;
    b->tail = t;
    b->count = n;
    if (!n)
        b->tail = b;
}

struct N0805e7f8 { char m[68]; N0805e7f8 *next; char n[0xa8 - 72]; unsigned short key; };
struct L0805e7f8 { int m0; int m4; N0805e7f8 *head; };
N0805e7f8 **find0805e7f8(L0805e7f8 *l, unsigned short key) __asm__("FUN_0805e7f8");
N0805e7f8 **find0805e7f8(L0805e7f8 *l, unsigned short key)
{
    N0805e7f8 **pp = &l->head;
    if (*pp) {
        do {
            if ((*pp)->key == key)
                break;
            pp = &(*pp)->next;
        } while (*pp);
    }
    return pp;
}

extern "C" int pthread_key_create(int *key, void (*destructor)(void *));
void run08059e1c(void *x, void *t) __asm__("FUN_08059e1c");

struct A08045488 { int m0; int m4; int m8; };
struct T08045488 {
    T08045488(int a, int b, int c);
    ~T08045488();
    char m[88];
};
void f08045488(A08045488 *a, void *x) __asm__("FUN_08045488");
void f08045488(A08045488 *a, void *x)
{
    T08045488 t(a->m0, a->m4, a->m8);
    run08059e1c(x, &t);
}

struct A08045444 { int m0; int m4; int *m8; };
struct T08045444 {
    T08045444(int a, int b, int c);
    ~T08045444();
    char m[20];
};
void f08045444(A08045444 *a, void *x) __asm__("FUN_08045444");
void f08045444(A08045444 *a, void *x)
{
    T08045444 t(a->m0, a->m4, *a->m8);
    run08059e1c(x, &t);
}

extern volatile int enabled080462c8 __asm__("d_0807f4e0");
int f08045ad8(int v) __asm__("FUN_08045ad8");
int f08045d40(int v) __asm__("FUN_08045d40");
int f08045e5c(int v) __asm__("FUN_08045e5c");
void f08046028(int v) __asm__("FUN_08046028");
void f080462c8() __asm__("FUN_080462c8");
void f080462c8()
{
    if (!enabled080462c8)
        return;
    f08045ad8(0);
    f08045d40(0);
    f08045e5c(0);
    f08046028(0);
}

int cmp08048244(const unsigned short *a, const unsigned short *b) __asm__("FUN_08048244");
int cmp08048244(const unsigned short *a, const unsigned short *b)
{
    int r = 0;
    int x = a != 0;
    int y = b != 0;
    if (x & y) {
        if (*a < *b)
            r = -1;
        else if (*a > *b)
            r = 1;
    }
    return r;
}

extern int created08057724 __asm__("d_0807fa9c");
extern int key08057724 __asm__("d_080806d0");
int f08057724() __asm__("FUN_08057724");
int f08057724()
{
    int ok = 0;
    if (!created08057724 && pthread_key_create(&key08057724, 0) == 0) {
        created08057724 = 1;
        ok = 1;
    }
    return ok;
}

struct M0805e6a8 {
    int type;
    short key;
    M0805e6a8(int t) : type(t), key(0) {}
};
struct N0805e6a8 { char m[0xa8]; short key; };
struct S0805e6a8 { int m0; int m4; N0805e6a8 *node; };
void send0805e670(S0805e6a8 *s, M0805e6a8 *m, int n) __asm__("FUN_0805e670");
void f0805e6a8(S0805e6a8 *s) __asm__("FUN_0805e6a8");
void f0805e6a8(S0805e6a8 *s)
{
    if (s->m4 != -1) {
        M0805e6a8 m(2);
        m.key = s->node->key;
        send0805e670(s, &m, sizeof m);
    }
}

struct E08044a98 {
    ~E08044a98();
    char m[0x9c];
};
void destroy08044a98(E08044a98 *p, int n) __asm__("FUN_08044a98");
void destroy08044a98(E08044a98 *p, int n)
{
    if (p) {
        E08044a98 *e = p + n;
        while (p != e)
            (--e)->~E08044a98();
    }
}

CHBString make0804933c(const char *a, const char *b) __asm__("FUN_0804933c");
int use08049160(void *x, const char *s) __asm__("FUN_08049160");
int f08049448(void *x, const char *a, const char *b) __asm__("FUN_08049448");
int f08049448(void *x, const char *a, const char *b)
{
    CHBString s = make0804933c(a, b);
    return use08049160(x, s.c_str());
}

extern "C" int TraceEvent(int, ...);
extern "C" void *memcpy(void *, const void *, unsigned);

struct M0804d0ec;
int idx0804d0ec(M0804d0ec *m, const int &key) __asm__("FUN_0804d0a8");
int *at0804d0ec(M0804d0ec *m, int i) __asm__("FUN_0804cbd8");
int get0804d0ec(char *o, int key) __asm__("FUN_0804d0ec");
int get0804d0ec(char *o, int key)
{
    M0804d0ec *m = (M0804d0ec *)(o + 32);
    int i = idx0804d0ec(m, key);
    int r = key;
    if (i != -1)
        r = at0804d0ec(m, i)[1];
    return r;
}
int get0804d12c(char *o, int key) __asm__("FUN_0804d12c");
int get0804d12c(char *o, int key)
{
    M0804d0ec *m = (M0804d0ec *)(o + 0x90);
    int i = idx0804d0ec(m, key);
    int r = key;
    if (i != -1)
        r = at0804d0ec(m, i)[1];
    return r;
}
int get0804d16c(char *o, int key) __asm__("FUN_0804d16c");
int get0804d16c(char *o, int key)
{
    M0804d0ec *m = (M0804d0ec *)(o + 4);
    int i = idx0804d0ec(m, key);
    int r = key;
    if (i != -1)
        r = at0804d0ec(m, i)[1];
    return r;
}

int err08056134() __asm__("FUN_08058394");
int f08056134(int a, int b, int c) __asm__("FUN_08056134");
int f08056134(int a, int b, int c)
{
    int r = 0;
    if (TraceEvent(0x4000001e, a, b, c) != -1 || err08056134() == 48)
        r = 1;
    return r;
}
int f08056178(int a, int b) __asm__("FUN_08056178");
int f08056178(int a, int b)
{
    int r = 0;
    if (b) {
        if (TraceEvent(0x30000020, a, b) != -1 || err08056134() == 48)
            r = 1;
    }
    return r;
}

extern const char tmpl0805ae2c[32] __asm__("d_080775d0");
void init08056d08(void *a, int b, int c, int d) __asm__("FUN_08056d08");
void f0805ae2c(void *a, int b, int c) __asm__("FUN_0805ae2c");
void f0805ae2c(void *a, int b, int c)
{
    memcpy(a, tmpl0805ae2c, 32);
    int f;
    if (b != 0)
        f = 1;
    else
        f = 0;
    init08056d08(a, f, 1, c);
}

struct C080672fc { char c; };
struct B080672fc { int m0; B080672fc &operator=(const B080672fc &o); };
struct A080672fc : B080672fc {
    C080672fc m4;
    int m8;
    int m12;
    A080672fc &operator=(const A080672fc &o);
};
A080672fc &A080672fc::operator=(const A080672fc &o)
{
    if (&o != this) {
        B080672fc::operator=(o);
        m4 = o.m4;
        m8 = o.m8;
        m12 = o.m12;
    }
    return *this;
}

struct V0805d3f6 { virtual ~V0805d3f6(); int m4; V0805d3f6 *next; };
struct L0805d3f6 { V0805d3f6 *head; V0805d3f6 *tail; void clear(); };
void L0805d3f6::clear()
{
    V0805d3f6 *n = head;
    while (n) {
        head = n->next;
        delete n;
        n = head;
    }
    head = 0;
    tail = 0;
}

struct K080699f4 { unsigned long long t; unsigned s; };
bool gt080699f4(const K080699f4 &a, const K080699f4 &b) __asm__("FUN_080699f4");
bool gt080699f4(const K080699f4 &a, const K080699f4 &b)
{
    bool r = false;
    if (&a != &b) {
        if (a.s > b.s)
            r = true;
        else if (a.s == b.s)
            r = a.t > b.t;
    }
    return r;
}

struct K08071a68 { int a; int b; unsigned c; };
bool gt08071a68(const K08071a68 &x, const K08071a68 &y) __asm__("FUN_08071a68");
bool gt08071a68(const K08071a68 &x, const K08071a68 &y)
{
    if (x.a != y.a)
        return x.a > y.a;
    if (x.b != -1 && y.b != -1) {
        if (x.b != y.b)
            return x.b > y.b;
        return x.c > y.c;
    }
    return false;
}

struct A0804ae74 { int m0; int m4; int m8; };
int g0804ae74(A0804ae74 *a, A0804ae74 *b) __asm__("FUN_0804c938");
int f0804ae74(A0804ae74 *a, A0804ae74 *b) __asm__("FUN_0804ae74");
int f0804ae74(A0804ae74 *a, A0804ae74 *b)
{
    int r = 0;
    if (g0804ae74(a, b) && (a->m8 < 0 || a->m8 == b->m8))
        r = 1;
    return r;
}

struct P0805b148;
void (**fn0805b130(P0805b148 *p))() __asm__("FUN_0805b130");
void next0805b0a4(P0805b148 *p) __asm__("FUN_0805b0a4");
struct P0805b148 { unsigned n; void run(); };
void P0805b148::run()
{
    unsigned c = n;
    for (unsigned i = 0; i < c; i++) {
        (*fn0805b130(this))();
        next0805b0a4(this);
    }
}

#include <sys/types.h>
extern "C" void *memset(void *, int, unsigned);
extern "C" int sem_getvalue(void *sem, int *v);
extern "C" int sem_post(void *sem);
extern "C" pid_t getpid(void);
extern "C" int SignalKill(unsigned nd, pid_t pid, int tid, int signo, int code, int value);
extern "C" int ClockId(pid_t pid, int tid);

void release0805413c(void *p) __asm__("FUN_0805413c");
void addref08054124(void *p) __asm__("FUN_08054124");
struct P080543b0 {
    void *m;
    P080543b0 &operator=(void *p);
};
P080543b0 &P080543b0::operator=(void *p)
{
    if (m != p) {
        if (m)
            release0805413c(m);
        m = p;
        if (p)
            addref08054124(p);
    }
    return *this;
}

struct S0805647c { int m0; char sem[16]; };
bool post0805647c(S0805647c *s) __asm__("FUN_0805647c");
bool post0805647c(S0805647c *s)
{
    int v = 0;
    int r = sem_getvalue(s->sem, &v);
    if (r == 0 && v <= 0)
        r = sem_post(s->sem);
    return r == 0;
}

struct S08056638 { int m0; int m4; int tid; int m12; int m16; volatile int pending; };
void f08056638(S08056638 *s) __asm__("FUN_08056638");
void f08056638(S08056638 *s)
{
    if (s->pending) {
        s->pending = 0;
        SignalKill(0, getpid(), s->tid, 18, 0, 0);
    }
}

struct S08057930 { char pad[108]; int tid; };
long long time080570b8(int id) __asm__("FUN_080570b8");
long long f08057930(S08057930 *s) __asm__("FUN_08057930");
long long f08057930(S08057930 *s)
{
    long long r = 0;
    int id = ClockId(0, s->tid);
    if (id != -1)
        r = time080570b8(id);
    return r;
}

extern int trace0807fa98 __asm__("d_0807fa98");
void send080561bc(int id, void *data, int len) __asm__("FUN_080561bc");
struct T0805c028 { int a; int b; int c; };
struct S0805c028 { char pad[28]; int m28; unsigned short m32; char pad2[10]; int m44; int m48; };
void f0805c028(S0805c028 *s) __asm__("FUN_0805c028");
void f0805c028(S0805c028 *s)
{
    if (trace0807fa98) {
        T0805c028 t;
        t.a = s->m32 | (s->m28 << 16);
        t.b = s->m48;
        t.c = s->m44;
        send080561bc(12, &t, 12);
    }
}
struct K0805c06c { int m0; unsigned short m4; };
struct S0805c06c { char pad[32]; int m32; int m36; };
void f0805c06c(S0805c06c *s, K0805c06c *k) __asm__("FUN_0805c06c");
void f0805c06c(S0805c06c *s, K0805c06c *k)
{
    if (trace0807fa98) {
        T0805c028 t;
        t.a = k->m4 | (k->m0 << 16);
        t.b = s->m36;
        t.c = s->m32;
        send080561bc(13, &t, 12);
    }
}

int a0806ce10(void *a, const char *b) __asm__("FUN_0806ce10");
int b0806ce50(void *a, const char *b) __asm__("FUN_0806ce50");
int c08063644(void *a, const char *b) __asm__("FUN_08063644");
void *f080636cc(void *a, const char *b) __asm__("FUN_080636cc");
void *f080636cc(void *a, const char *b)
{
    a0806ce10(a, b);
    b0806ce50(a, b + 0x10c);
    c08063644(a, b + 0x288);
    return a;
}
int a0806ce30(void *a, const char *b) __asm__("FUN_0806ce30");
int b0806ce70(void *a, const char *b) __asm__("FUN_0806ce70");
int c08063662(void *a, const char *b) __asm__("FUN_08063662");
void *f08063730(void *a, const char *b) __asm__("FUN_08063730");
void *f08063730(void *a, const char *b)
{
    a0806ce30(a, b);
    b0806ce70(a, b + 0x10c);
    c08063662(a, b + 0x288);
    return a;
}

struct K0806f088 { unsigned a; int b; unsigned c; };
int cmp0806f088(const K0806f088 &x, const K0806f088 &y) __asm__("FUN_0806f088");
int cmp0806f088(const K0806f088 &x, const K0806f088 &y)
{
    int r = 1;
    if (x.a > y.a)
        r = -1;
    else if (x.a == y.a) {
        if (x.b > y.b)
            r = -1;
        else if (x.b == y.b) {
            if (x.c > y.c)
                r = -1;
            else if (x.c == y.c)
                r = 0;
        }
    }
    return r;
}

struct S080468b8 { char m[96]; };
struct R080468b8 { R080468b8(const S080468b8 &s); char m[16]; };
void fill080456bc(void *a, S080468b8 *s) __asm__("FUN_080456bc");
R080468b8 f080468b8(void *a) __asm__("FUN_080468b8");
R080468b8 f080468b8(void *a)
{
    S080468b8 s;
    memset(&s, 0, sizeof s);
    fill080456bc(a, &s);
    return R080468b8(s);
}

extern "C" char *strerror(int);
extern "C" void abort(void) __attribute__((noreturn));
extern "C" int pthread_key_delete(int key);
void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c");

struct X0804eb48 {
    virtual ~X0804eb48();
    int m[3];
    int m16;
};
extern char reg0804eb48[] __asm__("d_08080604");
int add0804eb48(void *reg, X0804eb48 *x, int v, int z) __asm__("FUN_0804e4dc");
void f0804eb48(X0804eb48 *x, int id) __asm__("FUN_0804eb48");
void f0804eb48(X0804eb48 *x, int id)
{
    if (id == 0xffff)
        id = (unsigned short)x->m16;
    if (!add0804eb48(reg0804eb48, x, id, 0) && x)
        delete x;
}
void f0804eb90(X0804eb48 *x, int id, int z) __asm__("FUN_0804eb90");
void f0804eb90(X0804eb48 *x, int id, int z)
{
    if (id == 0xffff)
        id = (unsigned short)x->m16;
    if (!add0804eb48(reg0804eb48, x, id, z) && x)
        delete x;
}

int *get080540cc() __asm__("FUN_08053b00");
int set08054090(int *p, int v) __asm__("FUN_08054090");
void start08053a58() __asm__("FUN_08053a58");
void f080540cc(int v) __asm__("FUN_080540cc");
void f080540cc(int v)
{
    set08054090(get080540cc(), v);
    if (!*get080540cc())
        start08053a58();
}

extern const char unknown08056514[] __asm__("s_080774f8");
extern const char fmt08056514[] __asm__("s_08077524");
void log08056514(int a, int b, const char *fmt, ...) __asm__("FUN_08059664");
void fatal08056514(int a, int err, const char *what) __asm__("FUN_08056514");
void fatal08056514(int a, int err, const char *what)
{
    const char *s = strerror(err);
    if (!s)
        s = unknown08056514;
    log08056514(a, 1, fmt08056514, what, err, s);
    abort();
}

extern int created08057764 __asm__("d_0807fa9c");
extern int key08057764 __asm__("d_080806d0");
extern const char file08057764[] __asm__("s_0807770c");
void f08057764() __asm__("FUN_08057764");
void f08057764()
{
    if (created08057764) {
        if (pthread_key_delete(key08057764) != 0)
            hbAssertFailed(0xa3, file08057764);
        created08057764 = 0;
    }
}

struct E0805ddd4 { char m[4]; char m4; char m5; };
struct T0805ddd4 { int m[4]; int m16; };
E0805ddd4 *at0805dda8(T0805ddd4 *t, unsigned i) __asm__("FUN_0805dda8");
void f0805ddd4(T0805ddd4 *t, unsigned from, unsigned to, char v) __asm__("FUN_0805ddd4");
void f0805ddd4(T0805ddd4 *t, unsigned from, unsigned to, char v)
{
    for (unsigned i = from; i <= to; i++)
        at0805dda8(t, i)->m5 = v;
    t->m16 = 0;
}
void f0805de18(T0805ddd4 *t, unsigned from, unsigned to, char v) __asm__("FUN_0805de18");
void f0805de18(T0805ddd4 *t, unsigned from, unsigned to, char v)
{
    for (unsigned i = from; i <= to; i++)
        at0805dda8(t, i)->m4 = v;
    t->m16 = 0;
}

void close08059b2c(void *p) __asm__("FUN_08059b2c");
void free08054dcc(void *p) __asm__("FUN_08054dcc");
struct M0805e7b0 { ~M0805e7b0(); char m[16]; };
struct S0805e7b0 { void *p; int m4; int m8; M0805e7b0 m12; int m28; int m[2]; int m40; ~S0805e7b0();
    void reset()
    {
        m8 = 0;
        m4 = 0;
        m28 = 0;
        m40 = 0;
        void *q = p;
        if (q) {
            close08059b2c(q);
            free08054dcc(q);
        }
    }
};
void close08059b2c(void *p) __asm__("FUN_08059b2c");
void free08054dcc(void *p) __asm__("FUN_08054dcc");
S0805e7b0::~S0805e7b0()
{
    reset();
}

extern "C" void *memset(void *, int, unsigned);
extern "C" void *memcpy(void *, const void *, unsigned);
extern "C" int iofunc_time_update(void *attr);
void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c");

int valid08059ea8(unsigned short v) __asm__("FUN_08059ea8");
bool f08046bf8(void *self, unsigned short *id) __asm__("FUN_08046bf8");
bool f08046bf8(void *self, unsigned short *id)
{
    bool r = true;
    if (*id != 0x7fff) {
        r = false;
        if (*id != 0xffff && valid08059ea8(*id))
            r = true;
        *id = 0x7fff;
    }
    return r;
}

struct V080525c8 { virtual ~V080525c8(); };
struct L080525c8 { ~L080525c8(); int m[4]; };
struct S080525c8 { V080525c8 *m0; L080525c8 *m4; void clear(); };
void clear080525c8(S080525c8 *s) __asm__("FUN_080525c8");
void clear080525c8(S080525c8 *s)
{
    delete s->m4;
    s->m4 = 0;
    delete s->m0;
    s->m0 = 0;
}

extern char str08058b64[] __asm__("d_0807798c");
struct S08058b64 {
    short m0;
    int m4;
    int m8;
    int m12;
    long long m16;
    char *m24;
    char m28;
    char pad[67];
    S08058b64();
};
S08058b64::S08058b64()
{
    memset(this, 0, sizeof *this);
    m0 = 0x7fff;
    m4 = -2;
    m8 = 0;
    m12 = -1;
    m28 = 0;
    m16 = 0;
    m24 = str08058b64;
}

struct S0805fa58 { int m0; int m4; };
int find0805f9e8(int a, int b, const int *key, int z) __asm__("FUN_0805f9e8");
int check0805f98c(S0805fa58 *s, int i, int key) __asm__("FUN_0805f98c");
int f0805fa58(S0805fa58 *s, int key) __asm__("FUN_0805fa58");
int f0805fa58(S0805fa58 *s, int key)
{
    int i = find0805f9e8(s->m0, s->m4, &key, 0);
    if (!check0805f98c(s, i, key))
        i = s->m4;
    return i;
}

struct E08069ba8 { char m[0x10c]; };
struct S08069ba8 { int m0; int m4; int idx; int m12; E08069ba8 *data; };
extern const char file08069ba8[] __asm__("s_0807b3c0");
void f08069ba8(S08069ba8 *s, const E08069ba8 *p) __asm__("FUN_08069ba8");
void f08069ba8(S08069ba8 *s, const E08069ba8 *p)
{
    int a = !s->data;
    int b = !p;
    if (a | b) {
        hbAssertFailed(0xb6, file08069ba8);
        return;
    }
    E08069ba8 *d = s->data + s->idx;
    memcpy(d, p, 0x10c);
}

struct E0806fbf4 { char m[48]; };
struct T0806fbf4 { unsigned count; int m4; E0806fbf4 e[1]; };
struct S0806fbf4 { T0806fbf4 *tbl; };
int fallback0806fab0(S0806fbf4 *s) __asm__("FUN_0806fab0");
int f0806fbf4(S0806fbf4 *s, const void *src, unsigned i) __asm__("FUN_0806fbf4");
int f0806fbf4(S0806fbf4 *s, const void *src, unsigned i)
{
    int r = 1;
    if (s->tbl && i < s->tbl->count)
        memcpy(&s->tbl->e[i], src, sizeof(E0806fbf4));
    else
        r = fallback0806fab0(s);
    return r;
}

struct A08070ea0 { int m0; int flags; };
struct S08070ea0 { char pad[0xe8]; A08070ea0 attr; };
void f08070ea0(S08070ea0 *s, int rd, int wr) __asm__("FUN_08070ea0");
void f08070ea0(S08070ea0 *s, int rd, int wr)
{
    if (rd)
        s->attr.flags |= 2;
    else if (!wr)
        return;
    if (wr)
        s->attr.flags |= 5;
    iofunc_time_update(&s->attr);
}

extern "C" void *memcpy(void *, const void *, unsigned);
void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c");

struct K08048438 { int m[5]; volatile int pending; };
struct S08048438 { int m0; int m4; K08048438 m8; char m32[8]; char m40[8]; int *m48; };
void lock080470d0(void *m) __asm__("FUN_080470d0");
void unlock08047128(void *m) __asm__("FUN_08047128");
void wake08056638(K08048438 *k) __asm__("FUN_08056638");
void f08048438(S08048438 *s, int v) __asm__("FUN_08048438");
void f08048438(S08048438 *s, int v)
{
    lock080470d0(s->m40);
    if (*s->m48 == 0)
        *s->m48 = v;
    unlock08047128(s->m40);
    wake08056638(&s->m8);
}

struct S0804afbc { S0804afbc(const S0804afbc &o); int a; int b; };
struct C0804afbc {
    int m0;
    S0804afbc m4;
    int m12;
    int m16;
    int m20;
    short m24;
    short m26;
    C0804afbc(const C0804afbc &o);
};
C0804afbc::C0804afbc(const C0804afbc &o)
    : m0(o.m0), m4(o.m4), m12(o.m12), m16(o.m16), m20(o.m20), m24(o.m24), m26(o.m26)
{
}

extern const char file0804ec24[] __asm__("s_08076a5c");
int get0804ec10() __asm__("FUN_0804ec10");
void a0804ea9c(int x, int a, int b) __asm__("FUN_0804ea9c");
void b0804eadc(int x, int a, int b) __asm__("FUN_0804eadc");
void f0804ec24(int a, int b) __asm__("FUN_0804ec24");
void f0804ec24(int a, int b)
{
    int x = get0804ec10();
    if (!x) {
        hbAssertFailed(0x9f, file0804ec24);
        return;
    }
    a0804ea9c(x, a, b);
}
void f0804ec74(int a, int b) __asm__("FUN_0804ec74");
void f0804ec74(int a, int b)
{
    int x = get0804ec10();
    if (!x) {
        hbAssertFailed(0xa8, file0804ec24);
        return;
    }
    b0804eadc(x, a, b);
}

extern const char file080536d8[] __asm__("s_08076f20");
struct C080536d8;
void start08053fe8(C080536d8 *c) __asm__("FUN_08053fe8");
struct C080536d8 {
    int m0;
    int m4;
    int m8;
    C080536d8(int a, int b);
};
C080536d8::C080536d8(int a, int b) : m0(a), m4(b), m8(-1)
{
    if (!b)
        hbAssertFailed(39, file080536d8);
    if (!a)
        hbAssertFailed(40, file080536d8);
    start08053fe8(this);
}

extern const char file08058b18[] __asm__("s_08077974");
struct E08058b18 { char m[96]; };
struct T08058b18 { int m0; int count; E08058b18 e[1]; };
struct C08058b18 {
    E08058b18 def;
    T08058b18 *tbl;
    E08058b18 &at(int i);
};
E08058b18 &C08058b18::at(int i)
{
    if (i >= 0 && tbl && i < tbl->count)
        return tbl->e[i];
    hbAssertFailed(0x8d, file08058b18);
    return def;
}

struct L0805986c {
    virtual void key();
    virtual ~L0805986c();
    L0805986c *prev;
    L0805986c *next;
    int id;
    L0805986c();
};
extern int disabled0805986c __asm__("d_0807fad8");
extern int counter0805986c __asm__("d_0807fadc");
extern L0805986c *tail0805986c __asm__("d_0807fae0");
extern L0805986c *head0805986c __asm__("d_0807fae4");
L0805986c::L0805986c() : prev(0), next(0), id(-1)
{
    if (!disabled0805986c) {
        id = counter0805986c++;
        prev = tail0805986c;
        if (!head0805986c)
            head0805986c = this;
        if (tail0805986c)
            tail0805986c->next = this;
        tail0805986c = this;
    }
}
L0805986c::~L0805986c()
{
    if (id >= 0) {
        if (prev)
            prev->next = next;
        else
            head0805986c = next;
        if (next)
            next->prev = prev;
        else
            tail0805986c = prev;
    }
    next = 0;
    prev = 0;
}

struct K08062938 { int a; int b; char c[8]; };
bool cmp0804c3c0(const char *a, const char *b) __asm__("FUN_0804c3c0");
bool gt08062938(const K08062938 &x, const K08062938 &y) __asm__("FUN_08062938");
bool gt08062938(const K08062938 &x, const K08062938 &y)
{
    if (x.a != y.a)
        return x.a > y.a;
    if (x.b != -1 && y.b != -1) {
        if (x.b != y.b)
            return x.b > y.b;
        return cmp0804c3c0(x.c, y.c);
    }
    return false;
}

struct A08063680 { char m[0x10c]; };
struct B08063680 { char m[0x17c]; };
struct S08063680 {
    A08063680 a;
    B08063680 b;
    int x;
};
void copy08063680(S08063680 *d, const S08063680 *s) __asm__("FUN_08063680");
void copy08063680(S08063680 *d, const S08063680 *s)
{
    d->a = s->a;
    d->b = s->b;
    d->x = s->x;
}

extern "C" void *memset(void *, int, unsigned);
extern "C" unsigned atomic_sub_value(volatile unsigned *loc, unsigned decr);
inline void *operator new(unsigned, void *p) throw() { return p; }
void *operator new(unsigned) throw();

struct V08044924;
struct E08044924 { E08044924(const V08044924 &v); char m[0x9c]; };
void construct08044924(E08044924 *p, int n, const V08044924 &v) __asm__("FUN_08044924");
void construct08044924(E08044924 *p, int n, const V08044924 &v)
{
    if (p) {
        E08044924 *end = p + n;
        for (; p != end; p++)
            new (p) E08044924(v);
    }
}

struct S080456bc { short m0; int m4; int m8; int m12; long long m16; char *m24; char m28; };
struct O080456bc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(int a, S080456bc *s);
};
extern O080456bc *obj080456bc __asm__("d_0807f4dc");
void f080456bc(int a, S080456bc *s) __asm__("FUN_080456bc");
void f080456bc(int a, S080456bc *s)
{
    if (obj080456bc) {
        s->m4 = -2;
        s->m0 = 0x7fff;
        s->m8 = 0;
        s->m12 = -1;
        s->m16 = 0;
        s->m24 = 0;
        s->m28 = 0;
        obj080456bc->v5(a, s);
    }
}

struct X080486f4 {
    X080486f4(unsigned short id, int b);
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void run();
    char m[24];
};
struct S080486f4 { int m0; unsigned short id; void spawn(int b); };
void S080486f4::spawn(int b)
{
    X080486f4 *x = new X080486f4(id, b);
    x->run();
}

extern const char str08076d20[], str08076d24[], str08076d28[], str08076d2c[], str08076d30[], str08076d34[];
const char *name080519c8(int v) __asm__("FUN_080519c8");
const char *name080519c8(int v)
{
    switch (v) {
    case 8:
        return str08076d20;
    case 2:
        return str08076d24;
    case 4:
        return str08076d28;
    case 32:
        return str08076d2c;
    case 64:
        return str08076d30;
    default:
        return str08076d34;
    }
}

struct T08052914 { char m[12]; };
struct A08052914 { int m[4]; int m16; int m20; };
struct S08052914 { A08052914 *m0; void *m4; };
void g08052898(void *p, int z, T08052914 *t) __asm__("FUN_08052898");
void f08052914(S08052914 *s) __asm__("FUN_08052914");
void f08052914(S08052914 *s)
{
    void *p = s->m4;
    if (p) {
        T08052914 t;
        memset(&t, 0, sizeof t);
        g08052898(p, 0, &t);
    }
    if (s->m0) {
        s->m0->m20 = 0;
        s->m0->m16 = 0;
    }
}

struct P080548ac { int m0; volatile unsigned used; int m8; unsigned extra; int m16[4]; unsigned unit; int fill; };
void *free080548ac(void *p, P080548ac *pool) __asm__("FUN_080548ac");
void *free080548ac(void *p, P080548ac *pool)
{
    char *h = (char *)p;
    if (p) {
        h -= 4;
        unsigned n = *(unsigned *)h;
        atomic_sub_value(&pool->used, n);
        memset(h, pool->fill, (n + pool->extra) * pool->unit);
    }
    return h;
}

extern "C" int pthread_self(void);
extern "C" int pthread_setname_np(int tid, const char *name);
extern "C" void free(void *);
void *operator new(unsigned) throw();
void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c");
void hbLog(int module, int level, const char *fmt, ...) __asm__("FUN_08059664");

void run080454c8(void *x, void *t) __asm__("FUN_08059e1c");
struct A080454c8 { int m0; int *m4; int *m8; int m12; int m16; };
struct T080454c8 {
    T080454c8(int a, int b, int c, int d, int e);
    ~T080454c8();
    char m[80];
};
void f080454c8(A080454c8 *a, void *x) __asm__("FUN_080454c8");
void f080454c8(A080454c8 *a, void *x)
{
    T080454c8 t(a->m0, *a->m4, *a->m8, a->m12, a->m16);
    run080454c8(x, &t);
}

struct S0804c078 { int m[5]; int m20; unsigned short m24; };
extern const char file0804c078[] __asm__("s_08076740");
void a0804eb48(S0804c078 *s, int id) __asm__("FUN_0804eb48");
void b0804eb90(S0804c078 *s, int id, int z) __asm__("FUN_0804eb90");
void f0804c078(S0804c078 *s) __asm__("FUN_0804c078");
void f0804c078(S0804c078 *s)
{
    if (~s->m20 >= 0) {
        hbAssertFailed(59, file0804c078);
        a0804eb48(s, 0x7fff);
    } else
        b0804eb90(s, s->m24, 1);
}

struct P08053b00 { P08053b00(); char m[28]; };
extern P08053b00 *inst08053b00 __asm__("d_0807f628");
extern const char file08053b00[] __asm__("s_08076f9c");
P08053b00 *create08053b00() __asm__("FUN_08053b00");
P08053b00 *create08053b00()
{
    if (!inst08053b00) {
        inst08053b00 = new P08053b00;
        if (!inst08053b00)
            hbAssertFailed(120, file08053b00);
    }
    return inst08053b00;
}

struct H08054d7c { int m[5]; void *(*hook)(void *p, H08054d7c *h); };
extern H08054d7c *alloc08054d7c __asm__("d_0807f68c");
H08054d7c *default08054c38() __asm__("FUN_08054c38");
void release08054d7c(void *p) __asm__("FUN_08054d7c");
void release08054d7c(void *p)
{
    if (p) {
        H08054d7c *h = alloc08054d7c;
        if (!h)
            h = default08054c38();
        if (h->hook)
            p = h->hook(p, h);
        free(p);
    }
}

extern const char named08057418[] __asm__("s_08077638");
extern const char unnamed08057418[] __asm__("s_08077650");
void fail080564c0(int a, int b, int err, const char *what) __asm__("FUN_080564c0");
void setName08057418(const char *name) __asm__("FUN_08057418");
void setName08057418(const char *name)
{
    int r = pthread_setname_np(pthread_self(), name);
    if (r)
        fail080564c0(0, 4, r, name ? named08057418 : unnamed08057418);
}

struct S0805a2ec { int m0; char name[100]; void *m104; int m[4]; int m124; int m128[4]; int m144; };
extern const char fmt0805a2ec[] __asm__("s_08077a94");
void close08057000(void *p) __asm__("FUN_08057000");
void f0805a2ec(S0805a2ec *s) __asm__("FUN_0805a2ec");
void f0805a2ec(S0805a2ec *s)
{
    hbLog(0, 5, fmt0805a2ec, s->name);
    s->m144 = 0;
    void *p = s->m104;
    s->m124 = 1;
    s->m104 = 0;
    if (p)
        close08057000(p);
}

struct K08072454 { K08072454(int a, int b, int c); int a; int b; int c; };
struct L08072454;
int indexOf080723ac(L08072454 *l, const K08072454 &k) __asm__("FUN_080723ac");
K08072454 *at08072440(L08072454 *l, int i) __asm__("FUN_08072440");
struct S08072454 { char pad[48]; char list[4]; };
bool f08072454(S08072454 *s, int id) __asm__("FUN_08072454");
bool f08072454(S08072454 *s, int id)
{
    K08072454 k(id, -1, 0);
    L08072454 *l = (L08072454 *)s->list;
    int i = indexOf080723ac(l, k);
    bool r = false;
    if (i >= 0)
        r = at08072440(l, i)->b == 0;
    return r;
}
