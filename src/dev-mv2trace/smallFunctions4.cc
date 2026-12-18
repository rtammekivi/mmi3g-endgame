/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9Y08049668C1Ev=0x0804ad94 _Znwj=0x0804584c _Znaj=0x08045874 _ZN9D08047dacD1Ev=0x08047d54 _ZdlPv=0x08045790 */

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

struct T0804a624 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual int f4();
};

struct O0804a624 {
    virtual void f0();
    virtual void f1();
    virtual int f2(int v);
    virtual void f3();
    virtual void f4();
    virtual int f5(char *p, int n);
};

T0804a624 *get0804a624() __asm__("FUN_08043f40");

int has0804a6bc(S0804a6bc *s)
{
    O0804a624 *o = *(O0804a624 **)(s->p + 0x2064);
    if (o->f2(get0804a624()->f4()) == 0) {
        *(int *)(s->p + 0x2074) = 0;
        return 0;
    }
    char *p = s->p;
    int k = *(int *)(p + 88);
    if (k == 0) {
        O0804a624 *o2 = *(O0804a624 **)(p + 0x2064);
        char *a = p + *(int *)(p + 68);
        int r = o2->f5(a + 92, 1);
        if (r != 1) {
            *(int *)(s->p + 0x2074) = 0;
            return 0;
        }
        *(int *)(s->p + 0x2074) = r;
    } else {
        *(int *)(p + 88) = k - 1;
    }
    (*(int *)(s->p + 68))++;
    return 1;
}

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

extern unsigned int init0804a730[] __asm__("d_080515ec");
char *start0804a730(S0804a6bc *s) __asm__("FUN_0804a730");

char *start0804a730(S0804a6bc *s)
{
    char *r = (char *)s;
    if (has0804a6bc(s)) {
        char *p = s->p;
        short *d = (short *)(p + 60);
        unsigned char *q = (unsigned char *)p + *(int *)(p + 68);
        *d = q[91] | q[90] << 8;
        *(int *)(s->p + 64) = 0;
        *(int *)(s->p + 72) = *(int *)(s->p + 68);
        char *c = s->p + 0x2068;
        *(unsigned int *)(c + 8) = init0804a730[*(int *)(c + 4)];
        char *t = s->p;
        r = t + 24;
        if (*(short *)(t + 60) > 8192u)
            r = t;
    }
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

struct D080452a0;
D080452a0 *instance080452a0() __asm__("FUN_08047f6c");
void release080452a0(D080452a0 *d, int id) __asm__("FUN_08048f70");
int indexOfKey080452a0(void *map, const int *key) __asm__("FUN_08044944");
int removeKey080452a0(void *map, const int *key) __asm__("FUN_08045264");
void hbLog080452a0(int module, int level, const char *fmt, ...) __asm__("FUN_08046300");
extern char map080452a0[] __asm__("d_080518cc");
extern char mutex080452a0[] __asm__("d_080518f0");
extern "C" int pthread_mutex_unlock(void *m);
void unregister080452a0(int pid) __asm__("FUN_080452a0");

void unregister080452a0(int pid)
{
    release080452a0(instance080452a0(), pid);
    pthread_mutex_lock(mutex080452a0);
    if (indexOfKey080452a0(map080452a0, &pid) != -1)
        removeKey080452a0(map080452a0, &pid);
    else
        hbLog080452a0(0, 4, "Trying to unregister unknown PID: %d", pid);
    pthread_mutex_unlock(mutex080452a0);
}

struct C080496b0 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual int ready();
    virtual int closed();
    void *m4;
    int send(int ms) __asm__("FUN_080496b0");
};

int open0804adc4(void *p, const char *path, int mode) __asm__("FUN_0804adc4");
void sleep080496b0(unsigned int ms) __asm__("FUN_08046ae4");

int C080496b0::send(int ms)
{
    int r = 0;
    if (ready() && !closed()) {
        r = open0804adc4(m4, "/hbsystem/multicore/trace/0", 3);
        if (!closed())
            sleep080496b0(ms);
    }
    return r;
}

void push0804a7b0(void *q, unsigned char c) __asm__("FUN_0804bdf8");
char *advance0804a7b0(S0804a6bc *s) __asm__("FUN_0804a7b0");

char *advance0804a7b0(S0804a6bc *s)
{
    char *r = (char *)s;
    if (has0804a6bc(s)) {
        char *p = s->p;
        unsigned char *q = (unsigned char *)p + *(int *)(p + 68);
        push0804a7b0(p + 0x2068, q[91]);
        (*(int *)(s->p + 64))++;
        char *t = s->p;
        if (*(unsigned int *)(t + 64) >= *(unsigned short *)(t + 60))
            r = t + 32;
    }
    return r;
}

struct D0804837c {
    char m0[0x20a0];
    char m20a0[0x21a8 - 0x20a0];
    unsigned long long timeout;
    unsigned long long start;
};

void push0804837c(void *q, void *w) __asm__("FUN_0804a04c");
unsigned long long elapsed0804837c(unsigned long long t) __asm__("FUN_0804ce04");
void flush0804837c(D0804837c *d, int a, int b) __asm__("FUN_0804814c");
void send0804837c(D0804837c *d, void *w) __asm__("FUN_0804837c");

void send0804837c(D0804837c *d, void *w)
{
    push0804837c(d->m20a0, w);
    if (d->timeout > 0) {
        if (d->timeout < elapsed0804837c(d->start))
            flush0804837c(d, 2, 0);
    }
}

extern "C" int open(const char *path, int flags, ...);
extern const int modes0804adc4[] __asm__("d_0804ecac");

struct F0804adc4 {
    int m0;
    int m4;
    int fd;
    int err;
    int open(const char *path, int mode) __asm__("FUN_0804adc4");
};

int F0804adc4::open(const char *path, int mode)
{
    err = 0;
    if (fd != -1)
        goto fail;
    if (path == 0)
        goto fail;
    for (;;) {
        fd = ::open(path, modes0804adc4[mode]);
        if (fd >= 0)
            goto done;
        int e = *__get_errno_ptr();
        if (e == 4)
            continue;
        if (e == 0)
            goto done;
        break;
    }
fail:
    err = 3;
done:
    return err == 0;
}

struct D08047dac {
    char m0[0x2100];
    int thread;
    ~D08047dac();
};

extern D08047dac *instance08047dac __asm__("d_080504c8");
void stop08047dac(D08047dac *d) __asm__("FUN_0804928c");
int join08047dac(int t) __asm__("FUN_08047c34");
void destroy08047dac(int force) __asm__("FUN_08047dac");

void destroy08047dac(int force)
{
    D08047dac *d = instance08047dac;
    if (d) {
        stop08047dac(d);
        if (join08047dac(d->thread))
            d->thread = 0;
        if (force) {
            instance08047dac = 0;
            delete d;
        }
    }
}

extern "C" void *copy08049df0(void *d, const void *s, unsigned int n) __asm__("memcpy");
char *data08049df0(void *p) __asm__("FUN_080471a8");

struct B08049df0 {
    char m0[16];
    int len;
};

struct P08049df0 {
    char type;
    int id;
    int m8;
    B08049df0 m12;
    int read(char *out, int n) __asm__("FUN_08049df0");
};

int P08049df0::read(char *out, int n)
{
    B08049df0 *b = &m12;
    if (b->len + 5 != n)
        return 0;
    if (out == 0)
        return 0;
    copy08049df0(out, this, 1);
    copy08049df0(out + 1, &id, 4);
    char *d = out + 5;
    int l = b->len;
    if (l)
        copy08049df0(d, data08049df0(b), l);
    return 1;
}

struct V080494dc {
    virtual ~V080494dc();
};

struct G080494dc;
void ctor080494dc(void *p, G080494dc *g) __asm__("FUN_08049784");
G080494dc *open080494dc(void *p, int fd) __asm__("FUN_0804c5ec");

struct P080494dc {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual int busy();
    char m4[32];
    V080494dc *m36;
    int open(int fd) __asm__("FUN_080494dc");
};

int P080494dc::open(int fd)
{
    int r = 0;
    if (busy() == 0) {
        int v = fd;
        if (fd == 0)
            v = -1;
        else if (fd == -1)
            v = 0;
        delete m36;
        m36 = 0;
        G080494dc *g = open080494dc(m4, v);
        if (g) {
            void *p = operator new(16);
            if (p)
                ctor080494dc(p, g);
            m36 = (V080494dc *)p;
            r = 1;
        }
    }
    return r;
}

extern unsigned int crcXor0804bdf8[] __asm__("d_0805160c");
extern int crcReflect0804bdf8[] __asm__("d_080515fc");
extern unsigned short crcWidth0804bdf8[] __asm__("d_080515e4");
extern unsigned int crcTable0804bdf8[][256] __asm__("d_080505e4");

struct C0804bdf8 {
    int m0;
    int type;
    unsigned int crc;
};

void update0804bdf8(C0804bdf8 *c, unsigned char b) __asm__("FUN_0804bdf8");

void update0804bdf8(C0804bdf8 *c, unsigned char b)
{
    int t = c->type;
    unsigned int crc = c->crc ^ crcXor0804bdf8[t];
    unsigned char i;
    if (crcReflect0804bdf8[t]) {
        i = crc;
        crc >>= 8;
    } else {
        i = crc >> (crcWidth0804bdf8[t] - 8);
        crc <<= 8;
    }
    crc ^= crcTable0804bdf8[t][(unsigned char)(i ^ b)];
    c->crc = crc ^ crcXor0804bdf8[t];
    c->crc &= 0xffffffffu >> (32 - crcWidth0804bdf8[t]);
}
