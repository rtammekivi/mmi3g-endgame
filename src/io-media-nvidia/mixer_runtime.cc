/* asmtree-cflags: -O0 -fomit-frame-pointer -nopad */
struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

struct route {
    int id;
    int busy;
    int input;
};

struct nv_pair {
    int a;
    int b;
};

#define NV_TRACE ((struct nv_trace *)0x083807ac)
#define NV_TRACE_GUARD ((char *)0x0838079c)
#define NV_STDERR ((void *)0x08380678)
#define NV_ASSERT(x, line, s) \
    (x) || (fprintf(NV_STDERR, msg_assert, nvptr_file, line, s) && --*(volatile int *)0)

extern const char msg_assert[] __asm__("s_082970f4");
extern const char nvptr_file[] __asm__("s_08297ee4");
extern const char str_m_pt[] __asm__("s_08297f4c");
extern const char str_not_m_pt[] __asm__("s_08297f54");

extern "C" {
int fprintf(void *f, const char *fmt, ...);
int atexit(void (*fn)(void));
}
void nv_static_init(int init, int prio) __asm__("FUN_0804f32c");
void nvptr_release(void **p) __asm__("FUN_0804fab8");
void nv_trace_dtor(struct nv_trace *t) __asm__("FUN_0804fc6c");
void nv_trace_ctor(struct nv_trace *t) __asm__("FUN_0804fbac");

void nv_trace_tcf(void) __asm__("FUN_0804f698");
void nv_global_init(void) __asm__("FUN_0804f6b4");
void nv_global_fini(void) __asm__("FUN_0804f6d0");
void nvptr_dtor(void **p) __asm__("FUN_0804f6ec");
void *nvptr_deref(void **p) __asm__("FUN_0804f708");
void nvptr_init(void **p) __asm__("FUN_0804f768");
void **nvptr_addr(void **p) __asm__("FUN_0804f778");
int nv_succeeded(int hr) __asm__("FUN_0804f7d4");
int nv_failed(int hr) __asm__("FUN_0804f7ec");
void route_init(struct route *r) __asm__("FUN_0804f802");
void nv_pair_init(struct nv_pair *p) __asm__("FUN_0804f81e");
struct nv_trace *nv_trace_get(void) __asm__("FUN_0804f834");
void nv_trace_set_level(struct nv_trace *t, int level) __asm__("FUN_0804f874");

void nv_trace_tcf(void)
{
    nv_trace_dtor(NV_TRACE);
}

void nv_global_init(void)
{
    nv_static_init(1, 0xffff);
}

void nv_global_fini(void)
{
    nv_static_init(0, 0xffff);
}

void nvptr_dtor(void **p)
{
    nvptr_release(p);
}

void *nvptr_deref(void **p)
{
    NV_ASSERT(*p, 133, str_m_pt);
    return *p;
}

void nvptr_init(void **p)
{
    *p = 0;
}

void **nvptr_addr(void **p)
{
    NV_ASSERT(!*p, 106, str_not_m_pt);
    return p;
}

int nv_succeeded(int hr)
{
    return hr >= 0;
}

int nv_failed(int hr)
{
    return hr < 0;
}

void route_init(struct route *r)
{
    r->id = 0;
    r->busy = 0;
    r->input = 0;
}

void nv_pair_init(struct nv_pair *p)
{
    p->a = 0;
    p->b = 0;
}

struct nv_trace *nv_trace_get(void)
{
    if (*NV_TRACE_GUARD == 0) {
        nv_trace_ctor(NV_TRACE);
        *NV_TRACE_GUARD = 1;
        atexit(nv_trace_tcf);
    }
    return NV_TRACE;
}

void nv_trace_set_level(struct nv_trace *t, int level)
{
    t->level = level;
}
