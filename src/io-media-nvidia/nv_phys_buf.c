/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdaPv=0x08045984 atexit=0x08045b1c mmap=0x08045438 mphys=0x08044f94 munmap=0x08045108 */
struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

struct nv_phys_buf {
    void *virt;
    int phys;
};

struct nv_counter {
    int n;
};

extern struct nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_mutex_obj __asm__("d_08380ee0");
extern struct nv_phys_buf nv_phys_buf_obj __asm__("d_08380f7c");
extern char nv_phys_buf_guard __asm__("d_08380f6c");
extern struct nv_counter nv_counter_obj __asm__("d_08380f84");
extern char nv_counter_guard __asm__("d_08380f74");

void _ZdaPv(void *p);
int atexit(void (*fn)(void));
void *mmap(void *addr, unsigned len, int prot, int flags, int fd, long off);
int mphys(void *addr);
int munmap(void *addr, unsigned len);
void nv_mutex_destroy(void *m) __asm__("FUN_08165400");

struct nv_phys_buf *nv_phys_buf_get(void) __asm__("FUN_080abf20");
void nv_phys_buf_ctor1(struct nv_phys_buf *b) __asm__("FUN_080abf80");
void nv_phys_buf_ctor2(struct nv_phys_buf *b) __asm__("FUN_080abfe0");
void nv_phys_buf_dtor1(struct nv_phys_buf *b) __asm__("FUN_080ac040");
void nv_phys_buf_dtor2(struct nv_phys_buf *b) __asm__("FUN_080ac080");
void *nv_phys_buf_virt(struct nv_phys_buf *b) __asm__("FUN_080ac0c0");
int nv_phys_buf_phys(struct nv_phys_buf *b) __asm__("FUN_080ac0e0");
void nv_counter_ctor1(struct nv_counter *c) __asm__("FUN_080ac100");
void nv_counter_ctor2(struct nv_counter *c) __asm__("FUN_080ac120");
void nv_counter_dtor1(struct nv_counter *c) __asm__("FUN_080ac140");
void nv_counter_dtor2(struct nv_counter *c) __asm__("FUN_080ac160");
struct nv_counter *nv_counter_get(void) __asm__("FUN_080ac180");
int nv_counter_set(struct nv_counter *c, int n) __asm__("FUN_080ac1e0");
int nv_counter_reset(struct nv_counter *c) __asm__("FUN_080ac200");
void nv_trace_tcf2(void) __asm__("FUN_080ac220");
void nv_mutex_tcf2(void) __asm__("FUN_080ac260");
void nv_phys_buf_tcf(void) __asm__("FUN_080ac280");
void nv_counter_tcf(void) __asm__("FUN_080ac2c0");

struct nv_phys_buf *nv_phys_buf_get(void)
{
    if (__builtin_expect(nv_phys_buf_guard == 0, 0)) {
        nv_phys_buf_ctor2(&nv_phys_buf_obj);
        nv_phys_buf_guard = 1;
        atexit(nv_phys_buf_tcf);
    }
    return &nv_phys_buf_obj;
}

void nv_phys_buf_ctor1(struct nv_phys_buf *b)
{
    b->virt = 0;
    b->phys = 0;
    b->virt = mmap(0, 0x24c00, 0xb00, 0xb0000, -1, 0);
    if (b->virt == (void *)-1)
        b->phys = 0;
    else
        b->phys = mphys(b->virt);
}

void nv_phys_buf_ctor2(struct nv_phys_buf *b)
{
    b->virt = 0;
    b->phys = 0;
    b->virt = mmap(0, 0x24c00, 0xb00, 0xb0000, -1, 0);
    if (b->virt == (void *)-1)
        b->phys = 0;
    else
        b->phys = mphys(b->virt);
}

void nv_phys_buf_dtor1(struct nv_phys_buf *b)
{
    if (b->virt)
        munmap(b->virt, 0x24c00);
}

void nv_phys_buf_dtor2(struct nv_phys_buf *b)
{
    if (b->virt)
        munmap(b->virt, 0x24c00);
}

void *nv_phys_buf_virt(struct nv_phys_buf *b)
{
    return b->virt;
}

int nv_phys_buf_phys(struct nv_phys_buf *b)
{
    return b->phys;
}

void nv_counter_ctor1(struct nv_counter *c)
{
    c->n = 0;
}

void nv_counter_ctor2(struct nv_counter *c)
{
    c->n = 0;
}

void nv_counter_dtor1(struct nv_counter *c)
{
}

void nv_counter_dtor2(struct nv_counter *c)
{
}

struct nv_counter *nv_counter_get(void)
{
    if (__builtin_expect(nv_counter_guard == 0, 0)) {
        nv_counter_obj.n = 0;
        nv_counter_guard = 1;
        atexit(nv_counter_tcf);
    }
    return &nv_counter_obj;
}

int nv_counter_set(struct nv_counter *c, int n)
{
    c->n = n;
    return 0;
}

int nv_counter_reset(struct nv_counter *c)
{
    c->n = 0;
    return 0;
}

void nv_trace_tcf2(void)
{
    if (nv_trace_obj.buf)
        _ZdaPv(nv_trace_obj.buf);
}

void nv_mutex_tcf2(void)
{
    nv_mutex_destroy(&nv_mutex_obj);
}

void nv_phys_buf_tcf(void)
{
    if (nv_phys_buf_obj.virt)
        munmap(nv_phys_buf_obj.virt, 0x24c00);
}

void nv_counter_tcf(void)
{
}
