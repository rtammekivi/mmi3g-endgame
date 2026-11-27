/* asmtree-cflags: -O0 -fomit-frame-pointer */
struct elem8 {
    int a;
    int b;
};

struct iter {
    struct elem8 *p;
};

struct nv_alloc {
    char c;
};

struct nv_holder {
    void *p;
};

void iter2_base_init(struct iter *it) __asm__("FUN_08063d1a");
void nv_owner_destroy(void *p) __asm__("FUN_08063a74");
void *nv_registry_create(void *r) __asm__("FUN_0806395c");
void nv_alloc_init(struct nv_alloc *a) __asm__("FUN_08063a2c");
void nv_alloc_fini(struct nv_alloc *a) __asm__("FUN_08063a36");
void nv_holder_init(struct nv_holder *h, void *p, struct nv_alloc *a) __asm__("FUN_08063a40");

struct iter iter2_make(struct elem8 *const *p) __asm__("FUN_0806383c");
void iter2_ctor(struct iter *it, struct elem8 *const *p) __asm__("FUN_08063860");
struct iter iter2_add(const struct iter *it, const int *n) __asm__("FUN_08063884");
struct elem8 *iter2_deref(const struct iter *it) __asm__("FUN_080638c0");
void nv_owner_dtor(void *p) __asm__("FUN_080638d0");
void nv_holder_create(struct nv_holder *h) __asm__("FUN_080638ec");
void *nv_registry(void) __asm__("FUN_08063950");

struct iter iter2_make(struct elem8 *const *p)
{
    struct iter r;

    iter2_ctor(&r, p);
    return r;
}

void iter2_ctor(struct iter *it, struct elem8 *const *p)
{
    iter2_base_init(it);
    it->p = *p;
}

struct iter iter2_add(const struct iter *it, const int *n)
{
    struct iter r;
    struct elem8 *t;

    iter2_ctor(&r, (t = it->p + *n, &t));
    return r;
}

struct elem8 *iter2_deref(const struct iter *it)
{
    return it->p;
}

void nv_owner_dtor(void *p)
{
    nv_owner_destroy(p);
}

void nv_holder_create(struct nv_holder *h)
{
    struct nv_alloc a;

    nv_holder_init(h, nv_registry_create(nv_registry()), (nv_alloc_init(&a), &a));
    nv_alloc_fini(&a);
}

void *nv_registry(void)
{
    return (void *)0x083807e8;
}
