/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */

extern "C" {
void exit(int status) __attribute__((__noreturn__));
char *strncpy(char *dst, const char *src, unsigned int n);
int atomic_add_value(volatile unsigned int *p, unsigned int v);
int atomic_sub_value(volatile unsigned int *p, unsigned int v);
void atomic_add(volatile unsigned int *p, unsigned int v);
int pthread_join(int t, void **value);
int pthread_create(int *t, const void *attr, void *(*func)(void *), void *arg);
void *memset(void *p, int c, unsigned int n);
int *__get_errno_ptr();
void *malloc(unsigned int n);
void free(void *p);
int memcmp(const void *a, const void *b, unsigned int n);
int dispatch_unblock(void *ctp);
int pthread_cond_destroy(void *c);
int pthread_mutex_destroy(void *m);
int printf(const char *fmt, ...);
}

extern char name0804366c[] __asm__("d_08051a60");
void setname0804366c(char **p) __asm__("FUN_0804366c");

void setname0804366c(char **p)
{
    if (p)
        strncpy(name0804366c, *p, 20);
}

extern int stop08043ccc __asm__("d_08050048");
extern void *ctp08043ccc __asm__("d_08051aec");
void signal08043ccc(int sig) __asm__("FUN_08043ccc");

void signal08043ccc(int sig)
{
    if (sig == 15) {
        stop08043ccc = 1;
        dispatch_unblock(ctp08043ccc);
    }
}

struct W08044140 {
    unsigned short major;
    unsigned short minor;
    unsigned short patch;
};

extern W08044140 version08044140 __asm__("d_08051934");
extern const char fmt08044140[] __asm__("d_0804e5f0");
extern const char date08044140[] __asm__("d_0804e614");
void version08044140f() __asm__("FUN_08044140");

void version08044140f()
{
    printf(fmt08044140, version08044140.major, version08044140.minor, version08044140.patch, date08044140);
}

struct E080442a4 {
    int a;
    int b;
    E080442a4 *next;
};

struct Q080442a4 {
    int count;
    E080442a4 *head;
    E080442a4 *tail;
};

E080442a4 *pop0804430c(Q080442a4 *q) __asm__("FUN_0804430c");

E080442a4 *pop0804430c(Q080442a4 *q)
{
    E080442a4 *e = 0;
    if (q->count > 0) {
        e = q->head;
        q->head = e->next;
        if (!q->head)
            q->tail = q->head;
        q->count--;
        e->next = 0;
    }
    return e;
}

struct E08049fd4 {
    int m[7];
    E08049fd4 *next;
};

struct Q08049fd4 {
    int count;
    E08049fd4 *head;
    E08049fd4 *tail;
};

E08049fd4 *pop08049f04(Q08049fd4 *q) __asm__("FUN_08049f04");

E08049fd4 *pop08049f04(Q08049fd4 *q)
{
    E08049fd4 *e = 0;
    if (q->count > 0) {
        e = q->head;
        q->head = e->next;
        if (!q->head)
            q->tail = q->head;
        q->count--;
        e->next = 0;
    }
    return e;
}

int *ref080454e8(int *p, int v, unsigned int *q) __asm__("FUN_080454e8");

int *ref080454e8(int *p, int v, unsigned int *q)
{
    if (p) {
        p[0] = v;
        atomic_add_value(q + 1, v);
        p++;
    }
    return p;
}

int *a08045fc4() __asm__("FUN_08045f70");
int *b08045fc4() __asm__("FUN_0804b3e4");
int get08045fc4() __asm__("FUN_08045fc4");

int get08045fc4()
{
    int r = 0;
    int *a = a08045fc4();
    if (a != b08045fc4())
        r = *a;
    return r;
}

struct T08046200 {
    int a;
    int b;
};

extern const T08046200 init08046200 __asm__("d_0804e85c");
extern T08046200 cur08046200 __asm__("d_080504ac");
extern const char msg08046200[] __asm__("d_0804e864");
void log08046200(int a, int b, const char *fmt, ...) __asm__("FUN_08046300");
void die08046200() __asm__("FUN_08046200");

void die08046200()
{
    cur08046200 = init08046200;
    log08046200(0, 5, msg08046200);
    exit(1);
}

struct C080463ac {
    char m_d[168];
    unsigned short level;
};

C080463ac *get080463ac() __asm__("FUN_08046cc4");
int level080463ac() __asm__("FUN_080463ac");

int level080463ac()
{
    int r = 0x7fff;
    C080463ac *c = get080463ac();
    if (c)
        r = c->level;
    return r;
}

struct S080467c0 {
    int a;
    int mutex[2];
    int cond[2];
    int m20;
    int m24;
    int m28;
};

void destroy080467c0(S080467c0 *s) __asm__("FUN_080467c0");

void destroy080467c0(S080467c0 *s)
{
    pthread_cond_destroy(s->cond);
    pthread_mutex_destroy(s->mutex);
    s->m28 = 0;
    s->m20 = 0;
    s->m24 = 0;
    s->a = 0;
}

long long time08046b08(int id) __asm__("FUN_08046a90");
void now08046b08(long long *t) __asm__("FUN_08046b08");

void now08046b08(long long *t)
{
    long long v = time08046b08(2);
    if (t)
        *t = v;
}

struct R08046e60;

struct RV08046e60 {
    void *f[2];
    void (*destroy)(R08046e60 *r);
};

struct R08046e60 {
    RV08046e60 *vt;
    volatile unsigned int ref;
};

void release08046e60(R08046e60 *r) __asm__("FUN_08046e60");

void release08046e60(R08046e60 *r)
{
    bool alive = atomic_sub_value(&r->ref, 1) != 1;
    if (!alive)
        r->vt->destroy(r);
}

void set08046e94(R08046e60 **p, R08046e60 *r) __asm__("FUN_08046e94");

void set08046e94(R08046e60 **p, R08046e60 *r)
{
    *p = r;
    if (r)
        atomic_add(&r->ref, 1);
}

void copy08046ee0(R08046e60 **p, R08046e60 *const *o) __asm__("FUN_08046ee0");

void copy08046ee0(R08046e60 **p, R08046e60 *const *o)
{
    R08046e60 *r = *o;
    *p = r;
    if (r)
        atomic_add(&r->ref, 1);
}

R08046e60 **assign08047118(R08046e60 **p, R08046e60 *r) __asm__("FUN_08047118");

R08046e60 **assign08047118(R08046e60 **p, R08046e60 *r)
{
    R08046e60 *old = *p;
    if (old != r) {
        if (old)
            release08046e60(old);
        *p = r;
        if (r)
            atomic_add(&r->ref, 1);
    }
    return p;
}

void reset08046f58(R08046e60 **p) __asm__("FUN_08046f58");

void reset08046f58(R08046e60 **p)
{
    if (*p) {
        release08046e60(*p);
        *p = 0;
    }
}

extern char empty08047238[] __asm__("d_08051928");
void *alloc08047238(unsigned int n) __asm__("_Znaj");
void init08047238(void *p) __asm__("FUN_08047218");
void *make08047238(unsigned int n) __asm__("FUN_08047238");

void *make08047238(unsigned int n)
{
    void *r = empty08047238;
    if (n) {
        r = alloc08047238(n + 12);
        if (r)
            init08047238(r);
    }
    return r;
}

void free08047554(void *p) __asm__("_ZdaPv");
void drop08047554(void *p) __asm__("FUN_08047554");

void drop08047554(void *p)
{
    if (p == empty08047238)
        return;
    if (p != 0)
        free08047554(p);
}

extern char vt08047614[] __asm__("d_0804e9b0");
void a08047614(void **p) __asm__("FUN_08047768");
void b08047614(void **p) __asm__("FUN_08047704");
void ctor08047614(void **p) __asm__("FUN_08047614");

void ctor08047614(void **p)
{
    a08047614(p);
    b08047614(p + 1);
    p[0] = vt08047614;
    p[1] = vt08047614 + 32;
}

int join08047c34(int t) __asm__("FUN_08047c34");

int join08047c34(int t)
{
    int r;
    do
        r = pthread_join(t, 0);
    while (r == 4);
    return r == 0;
}

int join08049238(int t) __asm__("FUN_08049238");

int join08049238(int t)
{
    int r;
    do
        r = pthread_join(t, 0);
    while (r == 4);
    return r == 0;
}

void *run08047e84(void *arg) __asm__("FUN_08048478");
int start08047e84(void *arg) __asm__("FUN_08047e84");

int start08047e84(void *arg)
{
    int t = 0;
    while (pthread_create(&t, 0, run08047e84, arg) == 4)
        ;
    return t;
}

void *run0804a2f8(void *arg) __asm__("FUN_0804a358");
int start0804a2f8(void *arg) __asm__("FUN_0804a2f8");

int start0804a2f8(void *arg)
{
    int t = 0;
    while (pthread_create(&t, 0, run0804a2f8, arg) == 4)
        ;
    return t;
}

struct B080487d4 {
    int m[15];
};

struct S080487d4 {
    short a;
    B080487d4 b;
};

B080487d4 *assignb080487d4(B080487d4 *t, const B080487d4 *o) __asm__("FUN_08048504");
S080487d4 *assign080487d4(S080487d4 *t, const S080487d4 *o) __asm__("FUN_080487d4");

S080487d4 *assign080487d4(S080487d4 *t, const S080487d4 *o)
{
    if (t != o) {
        t->a = o->a;
        assignb080487d4(&t->b, &o->b);
    }
    return t;
}

int find08048a34(void *list, const void *v) __asm__("FUN_08047c5c");
void remove08048a34(void *list, int first, int last) __asm__("FUN_080489bc");
void removeOne08048a34(void *list, const void *v) __asm__("FUN_08048a34");

void removeOne08048a34(void *list, const void *v)
{
    int i = find08048a34(list, v);
    if (i >= 0)
        remove08048a34(list, i, i);
}

int find08048f38(void *list, const void *v) __asm__("FUN_0804842c");
void remove08048f38(void *list, int first, int last) __asm__("FUN_08046c14");
void removeOne08048f38(void *list, const void *v) __asm__("FUN_08048f38");

void removeOne08048f38(void *list, const void *v)
{
    int i = find08048f38(list, v);
    if (i >= 0)
        remove08048f38(list, i, i);
}

int find0804c764(void *list, const void *v) __asm__("FUN_0804c2c8");
void remove0804c764(void *list, int first, int last) __asm__("FUN_0804c708");
void removeOne0804c764(void *list, const void *v) __asm__("FUN_0804c764");

void removeOne0804c764(void *list, const void *v)
{
    int i = find0804c764(list, v);
    if (i >= 0)
        remove0804c764(list, i, i);
}

struct C08049580;

struct CV08049580 {
    void *f[8];
    int (*active)(C08049580 *c);
};

struct C08049580 {
    CV08049580 *vt;
};

struct S08049580 {
    int m[9];
    C08049580 *c;
};

int active08049580(S08049580 *s) __asm__("FUN_08049580");

int active08049580(S08049580 *s)
{
    int r = 0;
    if (s->c && s->c->vt->active(s->c))
        r = 1;
    return r;
}

int valid08049730(void *p) __asm__("FUN_0804afa0");

struct S08049730 {
    int a;
    void *p;
};

int active08049730(S08049730 *s) __asm__("FUN_08049730");

int active08049730(S08049730 *s)
{
    int r = 0;
    if (s->p && valid08049730(s->p))
        r = 1;
    return r;
}

struct N0804975c;

struct NV0804975c {
    void *f[5];
    int (*has)(N0804975c *n);
};

struct N0804975c {
    NV0804975c *vt;
    char *name;
};

extern char def0804975c[] __asm__("d_08051920");
char *name0804975c(N0804975c *n) __asm__("FUN_0804975c");

char *name0804975c(N0804975c *n)
{
    if (n->vt->has(n))
        return n->name;
    return def0804975c;
}

struct G08049784;

struct GV08049784 {
    void *f[3];
    int (*get)(G08049784 *g);
};

struct G08049784 {
    GV08049784 *vt;
};

extern char vt08049784[] __asm__("d_0804eb1c");
void base08049784(void **p, G08049784 *g) __asm__("FUN_0804be78");
void ctor08049784(void **p, G08049784 *g) __asm__("FUN_08049784");

void ctor08049784(void **p, G08049784 *g)
{
    base08049784(p, g);
    p[0] = vt08049784;
    p[1] = vt08049784 + 48;
    p[3] = (void *)g->vt->get(g);
}

int read08049828(void *p) __asm__("FUN_0804bfbc");
int fill08049828(int *p) __asm__("FUN_08049828");

int fill08049828(int *p)
{
    int r = read08049828(p);
    if (r <= 0) {
        p[3] = 0;
        r = 0;
    }
    return r;
}

void base08049a84(void *p) __asm__("FUN_0804997c");
void ctor08049a84(int *p) __asm__("FUN_08049a84");

void ctor08049a84(int *p)
{
    base08049a84(p + 1);
    p[7] = 0;
    void *r = memset(p, 0, 4);
    if (r != 0) {
    }
}

void lock0804a004(void *m) __asm__("FUN_080459e4");
void unlock0804a004(void *m) __asm__("FUN_08045a3c");
void push0804a004(int *q, void *e) __asm__("FUN_08049fd4");

struct G0804a004 {
    void *m;
    G0804a004(void *p) : m(p) { lock0804a004(p); }
    ~G0804a004() { unlock0804a004(m); }
};

bool put0804a004(char *t, void *e, int *q) __asm__("FUN_0804a004");

bool put0804a004(char *t, void *e, int *q)
{
    G0804a004 g(t + 28);
    push0804a004(q, e);
    return *q == 1;
}

struct IO08049c68;

struct IOV08049c68 {
    void *f[5];
    int (*io)(IO08049c68 *s, void *p, int n);
};

struct IO08049c68 {
    IOV08049c68 *vt;
};

unsigned short get16_08049c68(IO08049c68 *s) __asm__("FUN_08049c68");

unsigned short get16_08049c68(IO08049c68 *s)
{
    unsigned char b[2];
    s->vt->io(s, b, 2);
    return b[0] | b[1] << 8;
}

struct S08049d38 {
    char a;
    int b;
    int c;
    int d;
};

int *assignd08049d38(int *t, const int *o) __asm__("FUN_08047160");
S08049d38 *assign08049d38(S08049d38 *t, const S08049d38 *o) __asm__("FUN_08049d38");

S08049d38 *assign08049d38(S08049d38 *t, const S08049d38 *o)
{
    if (t != o) {
        t->a = o->a;
        t->b = o->b;
        t->c = 0;
        assignd08049d38(&t->d, &o->d);
    }
    return t;
}

struct In08049d6c {
    int a;
    int s;
    int m[2];
    int m16;
};

struct S08049d6c {
    int a;
    int pos;
    int m[1];
    In08049d6c in;
};

void *put08049d6c(int *s, const void *p) __asm__("FUN_08046e30");
void put08049d6cf(S08049d6c *s, const void *p) __asm__("FUN_08049d6c");

void put08049d6cf(S08049d6c *s, const void *p)
{
    In08049d6c *in = &s->in;
    put08049d6c(&in->s, p);
    s->pos = in->m16;
}

void *put08049d98(int *s, const void *p) __asm__("FUN_08047938");
void put08049d98f(S08049d6c *s, const void *p) __asm__("FUN_08049d98");

void put08049d98f(S08049d6c *s, const void *p)
{
    In08049d6c *in = &s->in;
    put08049d98(&in->s, p);
    s->pos = in->m16;
}

void put08049dc4(In08049d6c *in, const void *p) __asm__("FUN_08047334");
void put08049dc4f(S08049d6c *s, const void *p) __asm__("FUN_08049dc4");

void put08049dc4f(S08049d6c *s, const void *p)
{
    In08049d6c *in = &s->in;
    put08049dc4(in, p);
    s->pos = in->m16;
}

struct T0804a330 {
    int m[16];
    int n[5];
    int thread;
};

int start0804a330(T0804a330 *t) __asm__("FUN_0804a2f8");
void run0804a330(T0804a330 *t) __asm__("FUN_0804a330");

void run0804a330(T0804a330 *t)
{
    int *n = t->m + 16;
    if (!n[5])
        n[5] = start0804a330(t);
}

struct C0804a600;

struct CV0804a600 {
    C0804a600 *(*next)(C0804a600 *c);
};

struct C0804a600 {
    CV0804a600 *vt;
};

struct S0804a600 {
    int m[14];
    C0804a600 *c;
};

void next0804a600(S0804a600 *s) __asm__("FUN_0804a600");

void next0804a600(S0804a600 *s)
{
    if (s->c)
        s->c = s->c->vt->next(s->c);
}

struct S0804a708 {
    int a;
    char *p;
};

int has0804a708(S0804a708 *s) __asm__("FUN_0804a624");
char *get0804a708(S0804a708 *s) __asm__("FUN_0804a708");

char *get0804a708(S0804a708 *s)
{
    char *r = (char *)s;
    if (has0804a708(s))
        r = s->p + 16;
    return r;
}

char *get0804a814(S0804a708 *s) __asm__("FUN_0804a814");

char *get0804a814(S0804a708 *s)
{
    char *r = (char *)s;
    if (has0804a708(s))
        r = s->p + 40;
    return r;
}

extern char vt0804ad94[] __asm__("d_0804ec68");
void ctor0804ad94(void **p) __asm__("FUN_0804ad94");

void ctor0804ad94(void **p)
{
    ctor08047614(p);
    p[0] = vt0804ad94;
    p[1] = vt0804ad94 + 44;
    p[2] = (void *)-1;
    p[3] = 0;
}

int *find0804bb64(void *list) __asm__("FUN_08046c70");

struct S0804bb64 {
    int m[3];
    void *list;
};

int get0804bb64(S0804bb64 *s) __asm__("FUN_0804bb64");

int get0804bb64(S0804bb64 *s)
{
    int r = 0x7fff7fff;
    int *e = find0804bb64(s->list);
    if (e)
        r = *e;
    return r;
}

extern S0804bb64 cur0804bb90 __asm__("d_08051a0c");
void *get0804bb90() __asm__("FUN_08046cc4");
int level0804bb90() __asm__("FUN_0804bb90");

int level0804bb90()
{
    int r = 0xffff7fff;
    bool on = get0804bb90() != 0;
    if (on)
        r = get0804bb64(&cur0804bb90);
    return r;
}

extern char vt0804be78[] __asm__("d_0804ed08");
void ctor0804be78(void **p, void *v) __asm__("FUN_0804be78");

void ctor0804be78(void **p, void *v)
{
    ctor08047614(p);
    p[2] = v;
    p[0] = vt0804be78;
    p[1] = vt0804be78 + 48;
}

struct D0804c850;

struct DV0804c850 {
    void *f[2];
    int (*open)(D0804c850 *d);
};

struct D0804c850 {
    DV0804c850 *vt;
    int fd;
};

void close0804c850(int fd) __asm__("FUN_0804cb78");
void close0804c850f(D0804c850 *d) __asm__("FUN_0804c850");

void close0804c850f(D0804c850 *d)
{
    if (d->vt->open(d)) {
        close0804c850(d->fd);
        d->fd = -1;
    }
}

extern "C" {
int signal(int sig, int handler);
int pthread_mutexattr_init(void *attr);
int pthread_mutexattr_setrecursive(void *attr, int recursive);
int pthread_mutex_init(void *m, const void *attr);
int pthread_mutexattr_destroy(void *attr);
}

struct A08044210 {
    int m[8];
};

extern char mutex08044210[] __asm__("d_080518f0");
int start08044210() __asm__("FUN_08047f6c");
void init08044210() __asm__("FUN_08044210");

void init08044210()
{
    A08044210 attr;
    signal(13, 1);
    pthread_mutexattr_init(&attr);
    pthread_mutexattr_setrecursive(&attr, 2);
    pthread_mutex_init(mutex08044210, &attr);
    pthread_mutexattr_destroy(&attr);
    start08044210();
}

struct S08049260 {
    char m_d[84];
    int m84;
};

void stop08049260(S08049260 *s) __asm__("FUN_08049ee8");
void join08049260(S08049260 *s) __asm__("FUN_08049260");

void join08049260(S08049260 *s)
{
    stop08049260(s);
    join08049238(s->m84);
    s->m84 = 0;
}

struct S0804928c {
    char m_d[8];
    char m8[0x20a0 - 8];
    S08049260 m20a0;
    char m_e[0x20f8 - 0x20a0 - 88];
    int m20f8;
};

extern char obj0804928c[] __asm__("d_08051920");
void post0804928c(void *p, void *o) __asm__("FUN_0804a3f0");
void stop0804928c(S0804928c *s) __asm__("FUN_0804928c");

void stop0804928c(S0804928c *s)
{
    s->m20f8 = 0;
    post0804928c(s->m8, obj0804928c);
    join08049260(&s->m20a0);
}

extern char obj08046540[] __asm__("d_08051908");
void ctor08046540(void *p, short a, int b, char c, bool d, short e, short f) __asm__("FUN_0804637c");
void init08046540() __asm__("FUN_08046540");

static void initObj08046540(int init, int priority)
{
    if (init == 1 && priority == 0xffff)
        ctor08046540(obj08046540, 0x7fff, 0, -1, false, 0x7fff, 0x7fff);
}

void init08046540()
{
    initObj08046540(1, 0xffff);
}

struct P08045514 {
    unsigned int m0;
    unsigned int m4;
    int m8;
    int *(*stamp)(int *p, int n, P08045514 *pool);
    int *(*release)(int *p, P08045514 *pool);
    unsigned int m20;
    unsigned int m24;
    int m28;
    int m32;
};

void *copy08045560(void *d, const void *s, unsigned int n) __asm__("memcpy");
int *release08045514(int *p, P08045514 *pool) __asm__("FUN_08045514");
int *stamp08045560(int *p, int n, P08045514 *pool) __asm__("FUN_08045560");

int *release08045514(int *block, P08045514 *pool)
{
    int *p = block;
    if (block) {
        p--;
        int n = *p;
        atomic_sub_value(&pool->m4, n);
        memset(p, pool->m32, (n + pool->m8) * pool->m28);
    }
    return p;
}

int *stamp08045560(int *block, int n, P08045514 *pool)
{
    int *p = block;
    if (block) {
        *block = n;
        p++;
        *p++ = pool->m20;
        copy08045560((char *)p + n, &pool->m24, 4);
        atomic_add_value(&pool->m4, n);
    }
    return p;
}

void die080455b0(int a, const char *what) __asm__("FUN_080462dc") __attribute__((noreturn));
int *check080455b0(int *block, P08045514 *pool) __asm__("FUN_080455b0");

int *check080455b0(int *block, P08045514 *pool)
{
    int *p = block;
    if (block) {
        p--;
        unsigned int guard = *p;
        p--;
        int n = *p;
        if (guard != pool->m20 || memcmp((char *)block + n, &pool->m24, 4) != 0)
            die080455b0(0, "corrupted memory block detected");
        atomic_sub_value(&pool->m4, n);
        memset(p, pool->m32, (n + pool->m8) * pool->m28);
    }
    return p;
}

extern P08045514 *pool08045628 __asm__("d_08050088");
P08045514 *init08045628() __asm__("FUN_08045628");
void *alloc080456d8(unsigned int n) __asm__("FUN_080456d8");
void free08045740(int *p) __asm__("FUN_08045740");

void *alloc080456d8(unsigned int n)
{
    void *r = 0;
    *__get_errno_ptr() = 0;
    if (n) {
        P08045514 *pool = pool08045628;
        if (!pool)
            pool = init08045628();
        r = malloc(n + pool->m8);
        if (pool->stamp)
            r = pool->stamp((int *)r, n, pool);
    }
    return r;
}

void free08045740(int *p)
{
    if (p) {
        P08045514 *pool = pool08045628;
        if (!pool)
            pool = init08045628();
        if (pool->release)
            p = pool->release(p, pool);
        free(p);
    }
}

extern P08045514 pool08050064 __asm__("d_08050064");
unsigned int flags08045628() __asm__("FUN_0804612c");

P08045514 *init08045628()
{
    P08045514 *p = pool08045628;
    if (!p) {
        P08045514 *g = &pool08050064;
        pool08045628 = g;
        p = g;
        g->m4 = 0;
        unsigned int flags = flags08045628();
        g->m0 = flags;
        g->m8 = 0;
        g->stamp = 0;
        g->release = 0;
        g->m28 = 0;
        g->m32 = 0xcd;
        if (flags) {
            g->m20 = 0xabbaaffe;
            g->m24 = 0xdeadbeef;
            g->m8 = 4;
            g->stamp = (int *(*)(int *, int, P08045514 *))ref080454e8;
            g->release = release08045514;
            if (flags >> 1 & 1) {
                g->m8 = 12;
                g->stamp = stamp08045560;
                g->release = check080455b0;
            }
            if (p->m0 >> 2 & 1)
                p->m28 = 1;
        }
    }
    return p;
}
