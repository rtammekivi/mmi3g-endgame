/* asmtree-cflags: -O0 -fomit-frame-pointer -nopad */
struct nv_alloc {
    char c;
};

struct nv_holder {
    void *p;
};

void nv_alloc_init(struct nv_alloc *a) __asm__("FUN_08063a2c");
void nv_alloc_fini(struct nv_alloc *a) __asm__("FUN_08063a36");
void nv_holder_init(struct nv_holder *h, void *p, struct nv_alloc *a) __asm__("FUN_08063a40");
void nv_holder_base_init(struct nv_holder *h, struct nv_alloc *a) __asm__("FUN_08063a68");
void nv_owner_destroy(void *p) __asm__("FUN_08063a74");

void nv_alloc_init(struct nv_alloc *a)
{
}

void nv_alloc_fini(struct nv_alloc *a)
{
}

void nv_holder_init(struct nv_holder *h, void *p, struct nv_alloc *a)
{
    nv_holder_base_init(h, a);
    h->p = p;
}

void nv_holder_base_init(struct nv_holder *h, struct nv_alloc *a)
{
}

void nv_owner_destroy(void *p)
{
}
