/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9M080499d4D1Ev=0x080499b0 _ZN9X080499d4D1Ev=0x080499d4 */

extern "C" {
void abort(void) __attribute__((__noreturn__));
void *dlsym(void *handle, const char *name);
unsigned int delay(unsigned int ms);
int *__get_errno_ptr(void);
void *pthread_getspecific(int key);
int pthread_mutex_lock(void *m);
int pthread_mutex_destroy(void *m);
int listen(int s, int backlog);
int accept(int s, void *addr, void *len);
int send(int s, const void *buf, unsigned int len, int flags);
int recv(int s, void *buf, unsigned int len, int flags);
}

void target08044268(int x) __asm__("FUN_08047dac");
void call08044268() __asm__("FUN_08044268");

void call08044268()
{
    target08044268(0);
}

struct T080442d4 {
    int m[3];
};

struct P080442d4 {
    int a;
    T080442d4 b;
};

void init080442d4(P080442d4 *p, const int *a, const T080442d4 *b) __asm__("FUN_080442d4");

void init080442d4(P080442d4 *p, const int *a, const T080442d4 *b)
{
    p->a = *a;
    p->b = *b;
}

char *at080445e0(void *list, int i) __asm__("FUN_080445a8");
char *second080445e0(void *list, int i) __asm__("FUN_080445e0");

char *second080445e0(void *list, int i)
{
    return at080445e0(list, i) + 4;
}

int cmp08044668(void *self, const int *a, const int *b) __asm__("FUN_08044668");

int cmp08044668(void *self, const int *a, const int *b)
{
    if (*a > *b)
        return -1;
    return *a < *b;
}

int cmp080446f8(void *self, const int *a, const int *b) __asm__("FUN_080446f8");

int cmp080446f8(void *self, const int *a, const int *b)
{
    if (*a > *b)
        return -1;
    return *a < *b;
}

int cmp0804b87c(void *self, const unsigned int *a, const unsigned int *b) __asm__("FUN_0804b87c");

int cmp0804b87c(void *self, const unsigned int *a, const unsigned int *b)
{
    if (*a > *b)
        return -1;
    return *a < *b;
}

struct S080449a8 {
    int a;
    int b;
};

S080449a8 *assign080449a8(S080449a8 *t, const S080449a8 *o) __asm__("FUN_080449a8");

S080449a8 *assign080449a8(S080449a8 *t, const S080449a8 *o)
{
    if (t != o) {
        t->a = o->a;
        t->b = o->b;
    }
    return t;
}

struct S08044d1c {
    int a;
    T080442d4 b;
};

S08044d1c *assign08044d1c(S08044d1c *t, const S08044d1c *o) __asm__("FUN_08044d1c");

S08044d1c *assign08044d1c(S08044d1c *t, const S08044d1c *o)
{
    if (t != o) {
        t->a = o->a;
        t->b = o->b;
    }
    return t;
}

void remove08045078(void *list, int first, int last) __asm__("FUN_08045000");
void removeAt08045078(void *list, int i) __asm__("FUN_08045078");

void removeAt08045078(void *list, int i)
{
    remove08045078(list, i, i);
}

int get08045f70() __asm__("FUN_0804bb90");
int use08045f70(int *p) __asm__("FUN_0804ba0c");
void call08045f70() __asm__("FUN_08045f70");

void call08045f70()
{
    int v = get08045f70();
    use08045f70(&v);
}

extern const char name08045f98[] __asm__("d_0804e81c");
extern char obj08045f98[] __asm__("d_08050494");
void hook08045f98() __asm__("FUN_08045f98");

void hook08045f98()
{
    void (*f)(void *, int) = (void (*)(void *, int))dlsym((void *)-2, name08045f98);
    if (f)
        f(obj08045f98, 8);
}

struct V0804612c {
    int a;
    int b;
};

extern V0804612c *cur0804612c __asm__("d_080504a8");
V0804612c *make0804612c() __asm__("FUN_08045ff8");
int get0804612c() __asm__("FUN_0804612c");

int get0804612c()
{
    V0804612c *v = cur0804612c;
    if (!v)
        v = make0804612c();
    return v->b;
}

void log08046238(int a, int b, const char *fmt, ...) __asm__("FUN_08046300");
extern const char msg08046238[] __asm__("d_0804e888");
void die08046238() __asm__("FUN_08046238");

void die08046238()
{
    log08046238(0, 5, msg08046238);
    abort();
}

extern const char msg080462dc[] __asm__("d_0804e8ac");
void die080462dc(int a, const char *what) __asm__("FUN_080462dc");

void die080462dc(int a, const char *what)
{
    log08046238(a, 1, msg080462dc, what);
    abort();
}

void seterrno08046b5c(int e) __asm__("FUN_08046b5c");

void seterrno08046b5c(int e)
{
    *__get_errno_ptr() = e;
}

int target08046b7c(int a, int b, int c) __asm__("FUN_08046a38");
int call08046b7c(int a, int b, int c) __asm__("FUN_08046b7c");

int call08046b7c(int a, int b, int c)
{
    return target08046b7c(a, b, c | 0x80000000);
}

int call08046bf8() __asm__("FUN_08046bf8");

int call08046bf8()
{
    return target08046b7c(0, 0, 0);
}

extern int on08046cc4 __asm__("d_080504c4");
extern int key08046cc4 __asm__("d_0805191c");
void *get08046cc4() __asm__("FUN_08046cc4");

void *get08046cc4()
{
    void *r = 0;
    if (on08046cc4)
        r = pthread_getspecific(key08046cc4);
    return r;
}

extern char vt08046d08[] __asm__("d_0804e57c");
void base08046d08(void **p) __asm__("FUN_08047614");
void ctor08046d08(void **p) __asm__("FUN_08046d08");

void ctor08046d08(void **p)
{
    base08046d08(p);
    p[0] = vt08046d08;
    p[1] = vt08046d08 + 44;
}

extern char vt0804997c[] __asm__("d_0804eb6c");
void base0804997c(void **p) __asm__("FUN_080474b8");
void ctor0804997c(void **p) __asm__("FUN_0804997c");

void ctor0804997c(void **p)
{
    base0804997c(p);
    p[0] = vt0804997c;
    p[1] = vt0804997c + 44;
}

struct W08046e30;

struct WV08046e30 {
    void *f[5];
    int (*write)(W08046e30 *s, const void *p, int n);
};

struct W08046e30 {
    WV08046e30 *vt;
};

W08046e30 *put08046e30(W08046e30 *s, const void *p) __asm__("FUN_08046e30");

W08046e30 *put08046e30(W08046e30 *s, const void *p)
{
    s->vt->write(s, p, 4);
    return s;
}

W08046e30 *put0804791a(W08046e30 *s, const void *p) __asm__("FUN_0804791a");

W08046e30 *put0804791a(W08046e30 *s, const void *p)
{
    s->vt->write(s, p, 1);
    return s;
}

W08046e30 *put08047938(W08046e30 *s, const void *p) __asm__("FUN_08047938");

W08046e30 *put08047938(W08046e30 *s, const void *p)
{
    s->vt->write(s, p, 2);
    return s;
}

void target08046ebc(void *p) __asm__("FUN_08046e60");
void call08046ebc(void **p) __asm__("FUN_08046ebc");

void call08046ebc(void **p)
{
    if (*p)
        target08046ebc(*p);
}

struct S080471a8 {
    int a;
    int b;
    char *c;
};

char *get080471a8(S080471a8 *s) __asm__("FUN_080471a8");

char *get080471a8(S080471a8 *s)
{
    return s->c + 8;
}

struct S080471f4 {
    int m[4];
    unsigned int m16;
    unsigned int m20;
};

int full080471f4(S080471f4 *s) __asm__("FUN_080471f4");

int full080471f4(S080471f4 *s)
{
    return s->m20 < s->m16;
}

struct S08047218 {
    void *vt;
    int a;
    char c;
};

extern char vt08047218[] __asm__("d_0804e988");
void ctor08047218(S08047218 *s) __asm__("FUN_08047218");

void ctor08047218(S08047218 *s)
{
    s->a = 0;
    s->vt = vt08047218;
    s->c = 0;
}

void target0804731c(void *p, int a, int b) __asm__("FUN_08047270");
void call0804731c(void *p, int a) __asm__("FUN_0804731c");

void call0804731c(void *p, int a)
{
    target0804731c(p, a, 0);
}

struct S080479c8 {
    int a;
    int b;
    int c;
    char d;
};

void zero080479c8(S080479c8 *s) __asm__("FUN_080479c8");

void zero080479c8(S080479c8 *s)
{
    s->a = 0;
    s->b = 0;
    s->c = 0;
    s->d = 0;
}

struct S080479e4 {
    int a;
    int b;
    int c;
};

void target080479e4(int *p, int v) __asm__("FUN_08045090");
void call080479e4(S080479e4 *s) __asm__("FUN_080479e4");

void call080479e4(S080479e4 *s)
{
    target080479e4(&s->c, s->a);
}

struct S08047ba4 {
    short a;
    int b;
};

void target08047ba4(int *p, const void *v) __asm__("FUN_08047b54");
void init08047ba4(S08047ba4 *s, const short *a, const void *b) __asm__("FUN_08047ba4");

void init08047ba4(S08047ba4 *s, const short *a, const void *b)
{
    s->a = *a;
    target08047ba4(&s->b, b);
}

struct S08047e24 {
    int m[4];
    int m16;
};

void base08047e24(S08047e24 *s) __asm__("FUN_08047cfc");
void ctor08047e24(S08047e24 *s, int v) __asm__("FUN_08047e24");

void ctor08047e24(S08047e24 *s, int v)
{
    base08047e24(s);
    s->m16 = v;
}

void target08047e48(int *p) __asm__("FUN_08047a6c");
void init08047e48(S08047ba4 *s) __asm__("FUN_08047e48");

void init08047e48(S08047ba4 *s)
{
    s->a = 0;
    target08047e48(&s->b);
}

void free08048478(void *p) __asm__("FUN_080492c8");
int del08048478(void *p) __asm__("FUN_08048478");

int del08048478(void *p)
{
    if (p)
        free08048478(p);
    return 0;
}

void free0804a358(void *p) __asm__("FUN_0804a200");
int del0804a358(void *p) __asm__("FUN_0804a358");

int del0804a358(void *p)
{
    if (p)
        free0804a358(p);
    return 0;
}

void *first08049210(void *p) __asm__("FUN_08047f6c");
void second08049210(void *p, void *v) __asm__("FUN_08048a6c");
void call08049210(void *p, void *v) __asm__("FUN_08049210");

void call08049210(void *p, void *v)
{
    second08049210(first08049210(p), v);
}

void target080494c4(char *p) __asm__("FUN_0804c158");
void call080494c4(char *p) __asm__("FUN_080494c4");

void call080494c4(char *p)
{
    target080494c4(p + 4);
}

void target08049568(char *p) __asm__("FUN_0804c12c");
void call08049568(char *p) __asm__("FUN_08049568");

void call08049568(char *p)
{
    target08049568(p + 4);
}

struct S080495ac {
    int m[9];
    char *m36;
};

extern char def080495ac[] __asm__("d_08051920");
char *get080495ac(S080495ac *s) __asm__("FUN_080495ac");

char *get080495ac(S080495ac *s)
{
    char *r = s->m36;
    if (!r)
        r = def080495ac;
    return r;
}

extern char vt080495c8[] __asm__("d_0804eadc");
void base080495c8(void **p) __asm__("FUN_0804ab70");
void ctor080495c8(void **p) __asm__("FUN_080495c8");

void ctor080495c8(void **p)
{
    base080495c8(p);
    p[0] = vt080495c8;
    p[1] = 0;
}

int set08049718(S080479e4 *s) __asm__("FUN_08049718");

int set08049718(S080479e4 *s)
{
    return s->b != 0;
}

struct M080499d4 {
    char m_d[24];
    ~M080499d4();
};

struct X080499d4 {
    int a;
    M080499d4 m;
    int m28;
    ~X080499d4();
};

X080499d4::~X080499d4()
{
    m28 = 0;
}

struct R08049af0;

struct RV08049af0 {
    void *f[5];
    int (*io)(R08049af0 *s, void *p, int n);
};

struct R08049af0 {
    RV08049af0 *vt;
};

struct H08049af0 {
    int a;
    R08049af0 r;
};

void putc08049af0(H08049af0 *h, char c) __asm__("FUN_08049af0");

void putc08049af0(H08049af0 *h, char c)
{
    h->r.vt->io(&h->r, &c, 1);
}

unsigned char getc08049c48(R08049af0 *r) __asm__("FUN_08049c48");

unsigned char getc08049c48(R08049af0 *r)
{
    unsigned char c;
    r->vt->io(r, &c, 1);
    return c;
}

struct S08049cd4 {
    char a;
    int b;
    int c;
    int d;
};

void init08049cd4(int *p, int v) __asm__("FUN_08047414");
void ctor08049cd4(S08049cd4 *s, char a, int b) __asm__("FUN_08049cd4");

void ctor08049cd4(S08049cd4 *s, char a, int b)
{
    s->c = 0;
    s->a = a;
    s->b = b;
    init08049cd4(&s->d, 0);
}

void ctor08049cf4(S08049cd4 *s, char a) __asm__("FUN_08049cf4");

void ctor08049cf4(S08049cd4 *s, char a)
{
    s->b = 0;
    s->c = 0;
    s->a = a;
    init08049cd4(&s->d, 0);
}

void copy08049d14(int *p, const int *o) __asm__("FUN_08046f0c");
void ctor08049d14(S08049cd4 *s, const S08049cd4 *o) __asm__("FUN_08049d14");

void ctor08049d14(S08049cd4 *s, const S08049cd4 *o)
{
    s->a = o->a;
    s->b = o->b;
    s->c = 0;
    copy08049d14(&s->d, &o->d);
}

struct S08049ee8 {
    int m[9];
    int m36;
    int n[7];
    int m68;
};

void target08049ee8(int *p) __asm__("FUN_080469a4");
void call08049ee8(S08049ee8 *s) __asm__("FUN_08049ee8");

void call08049ee8(S08049ee8 *s)
{
    s->m68 = 0;
    target08049ee8(&s->m36);
}

void call0804a2e0(S08049ee8 *s) __asm__("FUN_0804a2e0");

void call0804a2e0(S08049ee8 *s)
{
    target08049ee8(&s->m36);
}

void lock0804a378(void *m) __asm__("FUN_0804a378");

void lock0804a378(void *m)
{
    int r = pthread_mutex_lock(m);
    if (r != 0) {
    }
}

void destroy0804cf18(void *m) __asm__("FUN_0804cf18");

void destroy0804cf18(void *m)
{
    int r = pthread_mutex_destroy(m);
    if (r != 0) {
    }
}

extern char vt0804a918[] __asm__("d_0804ec38");
void ctor0804a918(void **p, void *v) __asm__("FUN_0804a918");

void ctor0804a918(void **p, void *v)
{
    p[1] = v;
    p[0] = vt0804a918;
}

int valid0804afa0(S080479e4 *s) __asm__("FUN_0804afa0");

int valid0804afa0(S080479e4 *s)
{
    return s->c != -1;
}

void max0804bbd0(void *self, int *p) __asm__("FUN_0804bbd0");

void max0804bbd0(void *self, int *p)
{
    *p = 0x7fff7fff;
}

void max0804bbe8(void *self, int *p) __asm__("FUN_0804bbe8");

void max0804bbe8(void *self, int *p)
{
    *p = 0x7fff7fff;
}

extern char vt0804bd9c[] __asm__("d_0804ecf8");
extern int tab0804bd9c[] __asm__("d_080515ec");
void ctor0804bd9c(int *p, int i) __asm__("FUN_0804bd9c");

void ctor0804bd9c(int *p, int i)
{
    p[0] = (int)vt0804bd9c;
    p[1] = i;
    p[2] = tab0804bd9c[i];
}

struct O0804bf38;

struct OV0804bf38 {
    void *f[3];
    int (*run)(O0804bf38 *o);
};

struct O0804bf38 {
    OV0804bf38 *vt;
};

struct S0804bf38 {
    int a;
    int b;
    O0804bf38 *o;
};

void run0804bf38(S0804bf38 *s) __asm__("FUN_0804bf38");

void run0804bf38(S0804bf38 *s)
{
    s->o->vt->run(s->o);
}

struct Q0804bf4e {
    int a;
    int fd;
};

struct S0804bf4e {
    int a;
    int b;
    Q0804bf4e *q;
};

int open0804bf4e(S0804bf4e *s) __asm__("FUN_0804bf4e");

int open0804bf4e(S0804bf4e *s)
{
    return s->q->fd != -1;
}

int send0804c02c(int fd) __asm__("FUN_0804ccf8");
int ok0804c02c(S0804bf4e *s) __asm__("FUN_0804c02c");

int ok0804c02c(S0804bf4e *s)
{
    return send0804c02c(s->q->fd) > 0;
}

int recv0804c04c(int fd) __asm__("FUN_0804cc80");
int ok0804c04c(S0804bf4e *s) __asm__("FUN_0804c04c");

int ok0804c04c(S0804bf4e *s)
{
    return recv0804c04c(s->q->fd) > 0;
}

void base0804c26c(int *p, int n) __asm__("FUN_0804c23c");
void ctor0804c26c(int *p, int n) __asm__("FUN_0804c26c");

void ctor0804c26c(int *p, int n)
{
    base0804c26c(p, n);
    p[3] = 0;
}

int *at0804c32c(int *list, int i) __asm__("FUN_0804c2f8");
int *last0804c32c(int *list) __asm__("FUN_0804c32c");

int *last0804c32c(int *list)
{
    return at0804c32c(list, list[0] - 1);
}

void target0804c79c(char *p, const int *v) __asm__("FUN_0804c764");
void call0804c79c(char *p, int v) __asm__("FUN_0804c79c");

void call0804c79c(char *p, int v)
{
    target0804c79c(p + 8, &v);
}

extern char vt0804c7bc[] __asm__("d_0804ed68");
extern int count0804c7bc __asm__("d_0805161c");
void ctor0804c7bc(int *p, int a, int b) __asm__("FUN_0804c7bc");

void ctor0804c7bc(int *p, int a, int b)
{
    p[0] = (int)vt0804c7bc;
    p[1] = b;
    p[2] = a;
    count0804c7bc++;
}

int get0804c7e4(int *p) __asm__("FUN_0804caec");
void init0804c7e4(int *p) __asm__("FUN_0804c7e4");

void init0804c7e4(int *p)
{
    p[1] = get0804c7e4(p);
}

int valid0804c924(Q0804bf4e *q) __asm__("FUN_0804c924");

int valid0804c924(Q0804bf4e *q)
{
    return q->fd != -1;
}

int valid0804c93a(Q0804bf4e *q) __asm__("FUN_0804c93a");

int valid0804c93a(Q0804bf4e *q)
{
    return q->fd != -1;
}

int listen0804cbec(int s, int backlog) __asm__("FUN_0804cbec");

int listen0804cbec(int s, int backlog)
{
    return listen(s, backlog) != -1;
}

int accept0804cd70(int s) __asm__("FUN_0804cd70");

int accept0804cd70(int s)
{
    return accept(s, 0, 0);
}

int send0804cd88(int s, const void *buf, unsigned int len) __asm__("FUN_0804cd88");

int send0804cd88(int s, const void *buf, unsigned int len)
{
    return send(s, buf, len, 0);
}

int recv0804cda0(int s, void *buf, unsigned int len) __asm__("FUN_0804cda0");

int recv0804cda0(int s, void *buf, unsigned int len)
{
    return recv(s, buf, len, 0);
}

long long time0804ce44(int id) __asm__("FUN_0804cdb8");
extern long long start0804ce44 __asm__("d_08051a24");
void init0804ce44() __asm__("FUN_0804ce44");

void init0804ce44()
{
    start0804ce44 = time0804ce44(0);
}

extern char vt0804cf48[] __asm__("d_080505cc");
void ctor0804cf48(void **p) __asm__("FUN_0804cf48");

void ctor0804cf48(void **p)
{
    p[0] = vt0804cf48;
    p[1] = 0;
}
