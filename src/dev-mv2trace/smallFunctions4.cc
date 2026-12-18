/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9Y08049668C1Ev=0x0804ad94 _Znwj=0x0804584c _Znaj=0x08045874 */

extern char empty0804b360[] __asm__("d_080505cc");

struct S0804b360 {
    char *p;
    S0804b360() : p(empty0804b360) {}
};

extern S0804b360 obj0804b360 __asm__("d_0805193c");
void dtor0804b360(void *p) __asm__("FUN_0804b004");
void init0804b360(int init, int prio) __asm__("FUN_0804b360");

void *operator new(unsigned int, void *p) throw();
inline void *operator new(unsigned int, void *p) throw()
{
    return p;
}

void init0804b360(int init, int prio)
{
    if ((prio == 0xffff) & (init == 1))
        new (&obj0804b360) S0804b360;
    if ((prio == 0xffff) & (init == 0))
        dtor0804b360(&obj0804b360);
}

void global0804b360() __asm__("FUN_0804b3ac");

void global0804b360()
{
    init0804b360(1, 0xffff);
}

extern unsigned int crcTable[256] __asm__("d_08050094");
unsigned int crc32(const char *p, unsigned int n) __asm__("FUN_08045a74");

unsigned int crc32(const char *p, unsigned int n)
{
    unsigned int c = ~0u;
    if (p) {
        if (n) {
            do {
                c = crcTable[(*p++ ^ c) & 0xff] ^ (c >> 8);
            } while (--n);
        }
    }
    return ~c;
}

struct I0804c12c {
    virtual void f0();
    virtual void f1();
    virtual int f2();
};

struct H0804c12c {
    char m0[28];
    I0804c12c *m28;
    int ready() __asm__("FUN_0804c12c");
};

int H0804c12c::ready()
{
    int r = 0;
    if (m28 && m28->f2())
        r = 1;
    return r;
}

void *operator new(unsigned int n) throw();

struct Y08049668 {
    char m[16];
    Y08049668();
};

struct X08049668 {
    Y08049668 *m4;
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual int f4();
    int ensure() __asm__("FUN_08049668");
};

int X08049668::ensure()
{
    if (f4() == 0)
        m4 = new Y08049668;
    return f4();
}

extern "C" void *pthread_getspecific(int key);
extern int key08046c70 __asm__("d_0805191c");
extern int count08046c70 __asm__("d_080504b8");
int *slot08046c70(int i) __asm__("FUN_08046c70");

int *slot08046c70(int i)
{
    int *r = 0;
    char *base = (char *)pthread_getspecific(key08046c70);
    if (i >= 0 && (i < count08046c70) & (base != 0))
        r = (int *)(base + 0x118) + i;
    return r;
}

struct S0804a6bc {
    int a;
    char *p;
};

int has0804a6bc(S0804a6bc *s) __asm__("FUN_0804a624");
char *reset0804a6bc(S0804a6bc *s) __asm__("FUN_0804a6bc");

char *reset0804a6bc(S0804a6bc *s)
{
    char *r = (char *)s;
    *(short *)(s->p + 60) = 0;
    s->p[92] = 113;
    *(int *)(s->p + 68) = 0;
    if (has0804a6bc(s) && s->p[92] == -128)
        r = s->p + 8;
    return r;
}

char *match0804a83c(S0804a6bc *s) __asm__("FUN_0804a83c");

char *match0804a83c(S0804a6bc *s)
{
    char *r = (char *)s;
    if (has0804a6bc(s)) {
        char *p = s->p;
        unsigned char *q = (unsigned char *)p + *(int *)(p + 68);
        unsigned int v = q[91] | q[90] << 8;
        r = p + 48;
        if (*(unsigned int *)(p + 8304) != v)
            r = p;
    }
    return r;
}

extern "C" {
unsigned int strlen(const char *s);
char *strcpy(char *d, const char *s);
}
void *operator new[](unsigned int n) throw();

struct M0804c0b0 {
    int a;
    int b;
    char *s;
};

void init0804c0b0(M0804c0b0 *m, int a, int b, const char *s) __asm__("FUN_0804c0b0");

void init0804c0b0(M0804c0b0 *m, int a, int b, const char *s)
{
    m->a = a;
    m->b = b;
    m->s = 0;
    if (s) {
        m->s = new char[strlen(s) + 1];
        strcpy(m->s, s);
    }
}

struct W080498b0 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual int write(const char *p, unsigned int n);
    int writeAll(const char *p, unsigned int n) __asm__("FUN_080498b0");
};

int W080498b0::writeAll(const char *p, unsigned int n)
{
    unsigned int done = 0;
    int r;
    do {
        r = write(p + done, n - done);
        done += r;
    } while ((done < n) & (r != 0));
    return done == n;
}

extern "C" {
int TimerTimeout(int id, int flags, const void *notify, const unsigned long long *ntime, unsigned long long *otime);
int ClockTime(int id, const unsigned long long *nsec, unsigned long long *old);
int *__get_errno_ptr();
}

int hbTimeoutAt(unsigned long long deadline, int flags) __asm__("FUN_08046a38");

int hbTimeoutAt(unsigned long long deadline, int flags)
{
    int r;
    do
        r = TimerTimeout(2, flags, 0, &deadline, 0);
    while (r == -1 && *__get_errno_ptr() == 4);
    return r != -1;
}

unsigned long long hbClockGet(int id) __asm__("FUN_08046a90");

unsigned long long hbClockGet(int id)
{
    unsigned long long t = 0;
    int failed = ClockTime(id, 0, &t) == -1;
    if (t == 0)
        t++;
    if (failed)
        return 0;
    return t;
}

extern "C" {
void *memset(void *p, int c, unsigned int n);
unsigned short htons(unsigned short v);
unsigned int inet_addr(const char *s);
int setsockopt(int s, int level, int name, const void *val, int len);
int bind(int s, const void *addr, int len);
int pthread_mutexattr_init(void *attr);
int pthread_mutexattr_setrecursive(void *attr, int r);
int pthread_mutexattr_setpshared(void *attr, int s);
int pthread_mutex_init(void *m, const void *attr);
int pthread_mutex_lock(void *m);
int pthread_mutexattr_destroy(void *attr);
}

struct C0804ca68 {
    int family;
    int port;
    const char *addr;
};

struct A0804ca68 {
    unsigned char len;
    unsigned char family;
    unsigned short port;
    unsigned short addr[2];
    char zero[8];
};

void fillAddress(const C0804ca68 *c, A0804ca68 *a) __asm__("FUN_0804ca68");

int bindReuse(int fd, const C0804ca68 *c) __asm__("FUN_0804cb8c");

int bindReuse(int fd, const C0804ca68 *c)
{
    A0804ca68 a;
    int on = 1;
    setsockopt(fd, 0xffff, 4, &on, 4);
    fillAddress(c, &a);
    return bind(fd, &a, 16) != -1;
}

void initMutex(void *m, int unlocked, int shared) __asm__("FUN_0804cea8");

void initMutex(void *m, int unlocked, int shared)
{
    char attr[32];
    pthread_mutexattr_init(attr);
    pthread_mutexattr_setrecursive(attr, 2);
    int f;
    if (shared != 0)
        f = 1;
    else
        f = 0;
    pthread_mutexattr_setpshared(attr, f);
    pthread_mutex_init(m, attr);
    if (unlocked == 0)
        pthread_mutex_lock(m);
    pthread_mutexattr_destroy(attr);
}

unsigned long long hbDeadline(int ms) __asm__("FUN_08046b98");

unsigned long long hbDeadline(int ms)
{
    unsigned long long r = ~0ULL;
    if (ms >= 0) {
        if (ms != -1) {
            r = hbClockGet(2);
            int bad = r == 0;
            r += (unsigned long long)(unsigned int)ms * 1000000;
            if (bad)
                return 0;
        }
    }
    return r;
}

void lock0804a3f0(void *m) __asm__("FUN_0804a378");
void unlock0804a3f0(void *m) __asm__("FUN_0804a390");
void notify0804a3f0(void *p) __asm__("FUN_0804a2e0");
extern char none0804a3f0[] __asm__("d_08051920");

struct G0804a3f0 {
    void *m;
    G0804a3f0(void *x) : m(x) { lock0804a3f0(x); }
    ~G0804a3f0() { unlock0804a3f0(m); }
};

struct X0804a3f0 {
    char m0[76];
    char m76[8192];
    char m8268[24];
    char *state;
    char m8296[44];
    void *peer;
    void set(char *s) __asm__("FUN_0804a3f0");
};

void X0804a3f0::set(char *s)
{
    if (state != s) {
        G0804a3f0 g(m76);
        state = s;
        if (s != none0804a3f0 && peer)
            notify0804a3f0(peer);
    }
}
