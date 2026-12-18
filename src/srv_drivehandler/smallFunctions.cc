/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZdlPv=0x08054dcc _ZN9C0804914aC1ERKS_=0x0804914a _ZN9C0804c38e6assignERKS_=0x0804c38e _ZN9C0804c9ca6assignERKS_=0x0804c9ca _ZN9Z0804b1ecC1Ev=0x0804b1ec _ZN9Z0804cb04C1Ev=0x0804cb04 _ZN9Z0805b08cC1Ev=0x0805b08c */

void operator delete(void *p);

int f08043850() __asm__("FUN_08043850");
int f08043850()
{
    return 3;
}

int f080438a8() __asm__("FUN_080438a8");
int f080438a8()
{
    return 10;
}

int f08060860() __asm__("FUN_08060860");
int f08060860()
{
    return 50;
}

int f080597c0() __asm__("FUN_080597c0");
int f080597c0()
{
    return -1;
}

extern char d0807f498[] __asm__("d_0807f498");
void *f08043860(int *n) __asm__("FUN_08043860");
void *f08043860(int *n)
{
    *n = 8;
    return d0807f498;
}

extern char d0807f4b8[] __asm__("d_0807f4b8");
void *f08043878(int *n) __asm__("FUN_08043878");
void *f08043878(int *n)
{
    *n = 1;
    return d0807f4b8;
}

extern char d0807f4bc[] __asm__("d_0807f4bc");
void *f08043890(int *n) __asm__("FUN_08043890");
void *f08043890(int *n)
{
    *n = 8;
    return d0807f4bc;
}

void g08046860(int n) __asm__("FUN_08046860");
void g0805a508() __asm__("FUN_0805a508") __attribute__((noreturn));
void f08044908() __asm__("FUN_08044908");
void f08044908()
{
    g08046860(1);
    g0805a508();
}

extern char d08080248[] __asm__("d_08080248");
int g0805a910(void *p) __asm__("FUN_0805a910");
int f08045f5c() __asm__("FUN_08045f5c");
int f08045f5c()
{
    return g0805a910(d08080248);
}

int g08045648(int n) __asm__("FUN_08045648");
int f08046874() __asm__("FUN_08046874");
int f08046874()
{
    return g08045648(0);
}

int g080467e0(void *a, void *b, int c) __asm__("FUN_080467e0");
int f080469bc(void *a, void *b) __asm__("FUN_080469bc");
int f080469bc(void *a, void *b)
{
    return g080467e0(a, b, 0);
}

int g08046d10(int *p, int i) __asm__("FUN_08046d10");
int f08046d44(int *p) __asm__("FUN_08046d44");
int f08046d44(int *p)
{
    return g08046d10(p, *p - 1);
}

int g0805b0fc(int *p, int i) __asm__("FUN_0805b0fc");
int f0805b130(int *p) __asm__("FUN_0805b130");
int f0805b130(int *p)
{
    return g0805b0fc(p, *p - 1);
}

int g0805a628(void *a, void *b) __asm__("FUN_0805a628");
int f08048604(void *p, void *a, void *b) __asm__("FUN_08048604");
int f08048604(void *p, void *a, void *b)
{
    return g0805a628(a, b);
}

struct S80 {
    char m_d[80];
    int m_80;
};
int f0804861c(S80 *s) __asm__("FUN_0804861c");
int f0804861c(S80 *s)
{
    return s->m_80;
}

struct S108 {
    char m_d[108];
    int m_108;
};
int f0805a690(S108 *s) __asm__("FUN_0805a690");
int f0805a690(S108 *s)
{
    return s->m_108;
}

extern char d080762c4[] __asm__("d_080762c4");
extern void *d08080338 __asm__("d_08080338");
void f08048ff4() __asm__("FUN_08048ff4");
void f08048ff4()
{
    d08080338 = d080762c4;
}

int g0804c938() __asm__("FUN_0804c938");
int f080490a0() __asm__("FUN_080490a0");
int f080490a0()
{
    return g0804c938() ^ 1;
}

int g0804c300() __asm__("FUN_0804c300");
int f08049d08() __asm__("FUN_08049d08");
int f08049d08()
{
    return g0804c300() ^ 1;
}

struct C0804914a {
    int m_0;
    int m_4;
    C0804914a(const C0804914a &o);
};
C0804914a::C0804914a(const C0804914a &o) : m_0(o.m_0), m_4(o.m_4)
{
}

struct C0804c38e {
    int m_0;
    int m_4;
    void assign(const C0804c38e &o);
};
void C0804c38e::assign(const C0804c38e &o)
{
    int a = o.m_0;
    int b = o.m_4;
    m_0 = a;
    m_4 = b;
}

struct C0804c9ca {
    int m_0;
    int m_4;
    void assign(const C0804c9ca &o);
};
void C0804c9ca::assign(const C0804c9ca &o)
{
    int a = o.m_0;
    int b = o.m_4;
    m_0 = a;
    m_4 = b;
}

void *f0804932a(void *p) __asm__("FUN_0804932a");
void *f0804932a(void *p)
{
    return p;
}

void *f080508ae(void *p) __asm__("FUN_080508ae");
void *f080508ae(void *p)
{
    return p;
}

void *f080595ec(void *p) __asm__("FUN_080595ec");
void *f080595ec(void *p)
{
    return p;
}

void *f08057b14(void *p, void *q) __asm__("FUN_08057b14");
void *f08057b14(void *p, void *q)
{
    return q;
}

extern void *d0807f4ec __asm__("d_0807f4ec");
void f08049db4(void *p) __asm__("FUN_08049db4");
void f08049db4(void *p)
{
    d0807f4ec = p;
}

extern void *d0807f694 __asm__("d_0807f694");
void f080553dc(void *p) __asm__("FUN_080553dc");
void f080553dc(void *p)
{
    d0807f694 = p;
}

extern const char s08076420[] __asm__("s_08076420");
extern const char s08076430[] __asm__("s_08076430");
int g08055810(int line, const char *a, const char *b) __asm__("FUN_08055810");
int f08049dcc() __asm__("FUN_08049dcc");
int f08049dcc()
{
    return g08055810(284, s08076420, s08076430);
}

int g0805b30c(void *a, void *b, int c) __asm__("FUN_08055810");
int f0805b30c(void *a, void *b) __asm__("FUN_0805b30c");
int f0805b30c(void *a, void *b)
{
    return g0805b30c(a, b, 0);
}

void g0804a708() __asm__("FUN_0804a708");
int f0804a754() __asm__("FUN_0804a754");
int f0804a754()
{
    g0804a708();
    return 0;
}

struct Z0804b1ec {
    Z0804b1ec();
    int m_0, m_4, m_8, m_12;
};
Z0804b1ec::Z0804b1ec() : m_0(0), m_4(0), m_8(0), m_12(0)
{
}

struct Z0804cb04 {
    Z0804cb04();
    int m_0, m_4, m_8, m_12;
};
Z0804cb04::Z0804cb04() : m_0(0), m_4(0), m_8(0), m_12(0)
{
}

struct Z0805b08c {
    Z0805b08c();
    int m_0, m_4, m_8, m_12;
};
Z0805b08c::Z0805b08c() : m_0(0), m_4(0), m_8(0), m_12(0)
{
}

struct U24 {
    char m_d[24];
    unsigned short m_24;
};
unsigned short f0804c198(const U24 *s) __asm__("FUN_0804c198");
unsigned short f0804c198(const U24 *s)
{
    return s->m_24;
}

struct U32 {
    char m_d[32];
    unsigned short m_32;
};
unsigned short f0804c7b4(const U32 *s) __asm__("FUN_0804c7b4");
unsigned short f0804c7b4(const U32 *s)
{
    return s->m_32;
}

void f0804daa8(void *p, int *v) __asm__("FUN_0804daa8");
void f0804daa8(void *p, int *v)
{
    *v = 0x7fff7fff;
}

void f0804dac0(void *p, int *v) __asm__("FUN_0804dac0");
void f0804dac0(void *p, int *v)
{
    *v = 0x7fff7fff;
}

extern char d080805e4[] __asm__("d_080805e4");
int g0804dad8(void *o, void *p) __asm__("FUN_0804dad8");
int f0804dbc4(void *p) __asm__("FUN_0804dbc4");
int f0804dbc4(void *p)
{
    return g0804dad8(d080805e4, p);
}

extern char d0807f4f4[] __asm__("d_0807f4f4");
struct P0804e2c0 {
    int m_0;
    void *m_4;
};
void f0804e2c0(P0804e2c0 *p) __asm__("FUN_0804e2c0");
void f0804e2c0(P0804e2c0 *p)
{
    p->m_0 = 0;
    p->m_4 = d0807f4f4;
}

int g0805647c(void *p) __asm__("FUN_0805647c");
int f0804e8c4(char *p) __asm__("FUN_0804e8c4");
int f0804e8c4(char *p)
{
    return g0805647c(p + 108);
}

struct P0804ea80 {
    int m_0;
    int m_4;
    char *m_8;
    int m_12;
};
int f0804ea80(P0804ea80 *p) __asm__("FUN_0804ea80");
int f0804ea80(P0804ea80 *p)
{
    p->m_12 = 0;
    return f0804e8c4(p->m_8);
}

int g0804f998(void *p) __asm__("FUN_0804f998");
int f0804eadc(char *p) __asm__("FUN_0804eadc");
int f0804eadc(char *p)
{
    return g0804f998(p + 64);
}

extern char d08080604[] __asm__("d_08080604");
int g0804e530(void *p) __asm__("FUN_0804e530");
int f0804f088() __asm__("FUN_0804f088");
int f0804f088()
{
    return g0804e530(d08080604);
}

struct P0804f384 {
    int m_0;
    int m_4;
};
void f0804f384(P0804f384 *p, int a, int b) __asm__("FUN_0804f384");
void f0804f384(P0804f384 *p, int a, int b)
{
    p->m_0 = a;
    p->m_4 = b;
}

void f0804f396(P0804f384 *p, int a) __asm__("FUN_0804f396");
void f0804f396(P0804f384 *p, int a)
{
    p->m_0 = a;
    p->m_4 = 0;
}

bool f0804f3aa(const int *a, const int *b) __asm__("FUN_0804f3aa");
bool f0804f3aa(const int *a, const int *b)
{
    return *a == *b;
}

bool f0804f3c0(const unsigned *a, const unsigned *b) __asm__("FUN_0804f3c0");
bool f0804f3c0(const unsigned *a, const unsigned *b)
{
    return *a > *b;
}

struct P08050f80 {
    char m_d[16];
    int m_16;
    int m_20;
};
void f08050f80(P08050f80 *p) __asm__("FUN_08050f80");
void f08050f80(P08050f80 *p)
{
    p->m_20 = 0;
    p->m_16 = 0;
}

extern int *d0807f61c __asm__("d_0807f61c");
int *f08051218() __asm__("FUN_08051218");
int *f08051218()
{
    return d0807f61c;
}

struct P08051b06 {
    char m_d[20];
    int m_20;
};
struct Q08051b06 {
    char m_d[52];
    P08051b06 *m_52;
};
int f08051b06(Q08051b06 *q) __asm__("FUN_08051b06");
int f08051b06(Q08051b06 *q)
{
    return q->m_52->m_20;
}

int g08047860(void *p) __asm__("FUN_08047860");
int f08052508(char *p) __asm__("FUN_08052508");
int f08052508(char *p)
{
    return g08047860(p + 12);
}

int f08052b7c(int *p) __asm__("FUN_08052b7c");
int f08052b7c(int *p)
{
    return *p;
}

int g0805ae04(void *p, int a, int b) __asm__("FUN_0805ae04");
int f080534b8(void *p) __asm__("FUN_080534b8");
int f080534b8(void *p)
{
    return g0805ae04(p, 1, 0);
}

extern short d0807f624 __asm__("d_0807f624");
void f08053580() __asm__("FUN_08053580");
void f08053580()
{
    d0807f624 = 0;
}

int f08054114(int *p) __asm__("FUN_08054114");
int f08054114(int *p)
{
    return p[1];
}

int f080605bc(int *p) __asm__("FUN_080605bc");
int f080605bc(int *p)
{
    return p[2];
}

extern "C" int atomic_add_value(volatile unsigned *loc, unsigned incr) __asm__("FUN_08042918");
int f08054124(char *p) __asm__("FUN_08054124");
int f08054124(char *p)
{
    return atomic_add_value((volatile unsigned *)(p + 4), 1);
}

struct P08054440 {
    char m_d[16];
    unsigned m_16;
    unsigned m_20;
};
bool f08054440(const P08054440 *p) __asm__("FUN_08054440");
bool f08054440(const P08054440 *p)
{
    return p->m_20 < p->m_16;
}

void f08054d04(void *p, void (*fn)()) __asm__("FUN_08054d04");
void f08054d04(void *p, void (*fn)())
{
    fn();
}

void f080586a0(void *p, void (*fn)()) __asm__("FUN_080586a0");
void f080586a0(void *p, void (*fn)())
{
    fn();
}

int g080429a4(void *p) __asm__("FUN_080429a4");
void f0805642c(char *p) __asm__("FUN_0805642c");
void f0805642c(char *p)
{
    int r = g080429a4(p + 4);
    if (r != 0) {
    }
}

int g2080433ec(void *p) __asm__("FUN_080433ec");
void f0805348c(void *p) __asm__("FUN_0805348c");
void f0805348c(void *p)
{
    int r = g2080433ec(p);
    if (r != 0) {
    }
}

int f08056608(char *p) __asm__("FUN_08056608");
int f08056608(char *p)
{
    return g2080433ec(p + 12);
}

int g08043210(void *p) __asm__("FUN_08043210");
int f08056620(char *p) __asm__("FUN_08056620");
int f08056620(char *p)
{
    return g08043210(p + 12);
}

struct P080568bc {
    int m_0;
    int m_4;
    int m_8;
};
void f080568bc(P080568bc *p) __asm__("FUN_080568bc");
void f080568bc(P080568bc *p)
{
    p->m_0 = 0;
    p->m_4 = -1;
    p->m_8 = -1;
}

extern "C" int *__get_errno_ptr() __asm__("FUN_08042d78");
int f08057348() __asm__("FUN_08057348");
int f08057348()
{
    return *__get_errno_ptr();
}

int f08058394() __asm__("FUN_08058394");
int f08058394()
{
    return *__get_errno_ptr();
}

int g08057060(void *a, void *b, unsigned c) __asm__("FUN_08057060");
int f08057380(void *a, void *b, unsigned c) __asm__("FUN_08057380");
int f08057380(void *a, void *b, unsigned c)
{
    return g08057060(a, b, c | 0x80000000);
}

int f080573fc() __asm__("FUN_080573fc");
int f080573fc()
{
    return g08057060(0, 0, 0);
}

int g0804353c(void *a, void *b) __asm__("FUN_0804353c");
int f080583ac(void *a) __asm__("FUN_080583ac");
int f080583ac(void *a)
{
    return g0804353c(a, 0);
}

extern const char s080779c4[] __asm__("s_080779c4");
extern const char s080779e8[] __asm__("s_080779e8");
void g08059664(int a, int b, const char *s, ...) __asm__("FUN_08059664");
extern "C" void abort_() __asm__("FUN_08042af4") __attribute__((noreturn));
void f08058c10() __asm__("FUN_08058c10");
void f08058c10()
{
    g08059664(0, 5, s080779c4);
    abort_();
}

void f08058d20(int a, int b) __asm__("FUN_08058d20");
void f08058d20(int a, int b)
{
    g08059664(a, 1, s080779e8, b);
    abort_();
}

int g08058f70(void *p, int i) __asm__("FUN_08058f70");
int f08058fa8(void *p, int i) __asm__("FUN_08058fa8");
int f08058fa8(void *p, int i)
{
    return g08058f70(p, i) + 4;
}

extern int (*d0807fad0)() __asm__("d_0807fad0");
void f080595fc() __asm__("FUN_080595fc");
void f080595fc()
{
    int r = d0807fad0();
    if (r != 0) {
    }
}

struct P08059782 {
    char m_d[32];
    int m_32;
};
struct Q08059782 {
    int m_0;
    P08059782 *m_4;
};
void f08059782(Q08059782 *q) __asm__("FUN_08059782");
void f08059782(Q08059782 *q)
{
    if (q->m_4)
        q->m_4->m_32 = 1;
}

char *f08059be0(char *p) __asm__("FUN_08059be0");
char *f08059be0(char *p)
{
    return p + 4;
}

char *f08060530(char *p) __asm__("FUN_08060530");
char *f08060530(char *p)
{
    return p + 13;
}

struct P0805d3e0 {
    int m_0;
    void *m_4;
    int m_8;
};
void f0805d3e0(P0805d3e0 *p) __asm__("FUN_0805d3e0");
void f0805d3e0(P0805d3e0 *p)
{
    p->m_0 = 0;
    p->m_4 = p;
    p->m_8 = 0;
}

extern char d0807f608[] __asm__("d_0807f608");
struct P0805ed94 {
    void *m_0;
    void *m_4;
};
void f0805ed94(P0805ed94 *p) __asm__("FUN_0805ed94");
void f0805ed94(P0805ed94 *p)
{
    p->m_0 = d0807f608;
    p->m_4 = d0807f608;
}

struct P0805f2a8 {
    int m_0;
    int m_4;
    void *m_8;
};
void f0805f2a8(P0805f2a8 *p) __asm__("FUN_0805f2a8");
void f0805f2a8(P0805f2a8 *p)
{
    operator delete(p->m_8);
}

extern "C" int strcmp_(const char *a, const char *b) __asm__("FUN_080431f4");
int f0805f8ec(void *p, const char **a, const char **b) __asm__("FUN_0805f8ec");
int f0805f8ec(void *p, const char **a, const char **b)
{
    return strcmp_(*a, *b);
}

int g0805f918(void *a, void *b, int c) __asm__("FUN_0805f918");
int f0805f974(void *a, void *b, int *c) __asm__("FUN_0805f974");
int f0805f974(void *a, void *b, int *c)
{
    return g0805f918(a, b, *c);
}

struct P08060556 {
    char m_d[12];
    unsigned char m_12;
};
unsigned char f08060556(const P08060556 *p) __asm__("FUN_08060556");
unsigned char f08060556(const P08060556 *p)
{
    return p->m_12;
}

struct P0806056a {
    char m_d[352];
    int m_352;
};
int f0806056a(const P0806056a *p) __asm__("FUN_0806056a");
int f0806056a(const P0806056a *p)
{
    return p->m_352;
}

extern const char s08078860[] __asm__("s_08078860");
extern const char s08078868[] __asm__("s_08078868");
extern const char s08078874[] __asm__("s_08078874");
const char *f08060580() __asm__("FUN_08060580");
const char *f08060580()
{
    return s08078860;
}

const char *f08060594() __asm__("FUN_08060594");
const char *f08060594()
{
    return s08078868;
}

const char *f080605a8() __asm__("FUN_080605a8");
const char *f080605a8()
{
    return s08078874;
}

void f08060870(int *p) __asm__("FUN_08060870");
void f08060870(int *p)
{
    p[1]++;
}

void f08060884(int *p) __asm__("FUN_08060884");
void f08060884(int *p)
{
    p[2]++;
}

extern char d0808091c[] __asm__("d_0808091c");
int g08064148(void *p) __asm__("FUN_08064148");
int f08060c54() __asm__("FUN_08060c54");
int f08060c54()
{
    return g08064148(d0808091c);
}

int g080636cc(void *a, void *b) __asm__("FUN_080636cc");
int f08063714(void *a, void *b) __asm__("FUN_08063714");
int f08063714(void *a, void *b)
{
    return g080636cc(b, a);
}
