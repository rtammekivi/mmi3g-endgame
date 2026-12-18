/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: _Znaj=0x0806a498 */

extern "C" {
void exit(int status) __attribute__((__noreturn__));
int atomic_add_value(volatile unsigned int *p, unsigned int v);
int atomic_sub_value(volatile unsigned int *p, unsigned int v);
void *dlsym(void *handle, const char *name);
void *pthread_getspecific(int key);
}

extern int on0805781c __asm__("d_0807531c");
extern int key0805781c __asm__("d_080763f8");
void *get0805781c() __asm__("FUN_0806d270");

void *get0805781c()
{
    void *r = 0;
    if (on0805781c)
        r = pthread_getspecific(key0805781c);
    return r;
}

int *find0804da3c(void *list) __asm__("FUN_0806d204");

struct S0804da3c {
    int m[3];
    void *list;
};

int get0804da3c(S0804da3c *s) __asm__("FUN_0806c4fc");

int get0804da3c(S0804da3c *s)
{
    int r = 0x7fff7fff;
    int *e = find0804da3c(s->list);
    if (e)
        r = *e;
    return r;
}

extern S0804da3c cur0804da68 __asm__("d_080763bc");
int level0804da68() __asm__("FUN_0806c528");

int level0804da68()
{
    int r = 0xffff7fff;
    bool on = get0805781c() != 0;
    if (on)
        r = get0804da3c(&cur0804da68);
    return r;
}

int use08043804(int *p) __asm__("FUN_0806c374");
void call08043804() __asm__("FUN_0806adbc");

void call08043804()
{
    int v = level0804da68();
    use08043804(&v);
}

struct C08059818 {
    char m_d[168];
    unsigned short level;
};

C08059818 *get08059818() __asm__("FUN_0806d270");
int level08059818() __asm__("FUN_0806b2a0");

int level08059818()
{
    int r = 0x7fff;
    C08059818 *c = get08059818();
    if (c)
        r = c->level;
    return r;
}

extern const char name08058424[] __asm__("s_08073000");
extern char obj08058424[] __asm__("d_080752d8");
void hook08058424() __asm__("FUN_0806ade4");

void hook08058424()
{
    void (*f)(void *, int) = (void (*)(void *, int))dlsym((void *)-2, name08058424);
    if (f)
        f(obj08058424, 8);
}

int *a08058450() __asm__("FUN_0806adbc");
int *b08058450() __asm__("FUN_0806bd4c");
int get08058450() __asm__("FUN_0806ae10");

int get08058450()
{
    int r = 0;
    int *a = a08058450();
    if (a != b08058450())
        r = *a;
    return r;
}

struct R0805413c;

struct RV0805413c {
    void *f[2];
    void (*destroy)(R0805413c *r);
};

struct R0805413c {
    RV0805413c *vt;
    volatile unsigned int ref;
};

void release0805413c(R0805413c *r) __asm__("FUN_08069908");

void release0805413c(R0805413c *r)
{
    bool alive = atomic_sub_value(&r->ref, 1) != 1;
    if (!alive)
        r->vt->destroy(r);
}

int *ref08054880(int *p, int v, unsigned int *q) __asm__("FUN_08069f88");

int *ref08054880(int *p, int v, unsigned int *q)
{
    if (p) {
        p[0] = v;
        atomic_add_value(q + 1, v);
        p++;
    }
    return p;
}

struct S08054464 {
    void *vt;
    int a;
    char c;
};

extern char vt08054464[] __asm__("d_08072c3c");
void ctor08054464(S08054464 *s) __asm__("FUN_08069c1c");

void ctor08054464(S08054464 *s)
{
    s->a = 0;
    s->vt = vt08054464;
    s->c = 0;
}

extern char empty08054484[] __asm__("d_08076294");
void *alloc08054484(unsigned int n) __asm__("_Znaj");
void *make08054484(unsigned int n) __asm__("FUN_08069c3c");

void *make08054484(unsigned int n)
{
    void *r = empty08054484;
    if (n) {
        r = alloc08054484(n + 12);
        if (r)
            ctor08054464((S08054464 *)r);
    }
    return r;
}
