/* asmtree-cflags: -O0 -fomit-frame-pointer */
struct nv_unknown {
    virtual void v0();
    virtual void release();
};

#define NV_STDERR ((void *)0x08380678)
#define NV_ASSERT(x, line, s) \
    (x) || (fprintf(NV_STDERR, msg_assert, nvptr_file, line, s) && --*(volatile int *)0)

extern const char msg_assert[] __asm__("s_0829fd9c");
extern const char nvptr_file[] __asm__("s_0829fdbc");
extern const char str_m_pt[] __asm__("s_0829fe2c");

extern "C" {
int fprintf(void *f, const char *fmt, ...);
}

void *nvptr_arrow(void **p) __asm__("FUN_08077c98");
void dp_ptr_release(nv_unknown **pp) __asm__("FUN_08077cf8");

void *nvptr_arrow(void **p)
{
    NV_ASSERT(*p, 161, str_m_pt);
    return *p;
}

void dp_ptr_release(nv_unknown **pp)
{
    nv_unknown *p = *pp;

    if (p) {
        *pp = 0;
        p->release();
    }
}
