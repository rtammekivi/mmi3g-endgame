/* asmtree-cflags: -O0 -fomit-frame-pointer */
/* asmtree-syms: _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
struct elem8 {
    int a;
    int b;
};

struct vec {
    struct elem8 *start;
    struct elem8 *finish;
    struct elem8 *end;
};

void default_alloc_deallocate(void *p, unsigned n) __asm__("_ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj");

void vec_base_dtor(struct vec *v) __asm__("FUN_08063c70");
void vec_deallocate(struct vec *v, struct elem8 *p, unsigned n) __asm__("FUN_08063ca4");
void elem_deallocate(struct elem8 *p, unsigned n) __asm__("FUN_08063cc8");
void *nv_member12(char *x) __asm__("FUN_08063cf4");
void nv_noop_d04(void *a, void *b) __asm__("FUN_08063d04");
void nv_noop_d10(void *a) __asm__("FUN_08063d10");
void nv_noop_d1a(void *a) __asm__("FUN_08063d1a");

void vec_base_dtor(struct vec *v)
{
    vec_deallocate(v, v->start, v->end - v->start);
}

void vec_deallocate(struct vec *v, struct elem8 *p, unsigned n)
{
    elem_deallocate(p, n);
}

void elem_deallocate(struct elem8 *p, unsigned n)
{
    if (n)
        default_alloc_deallocate(p, n * 8);
}

void *nv_member12(char *x)
{
    return x + 12;
}

void nv_noop_d04(void *a, void *b)
{
}

void nv_noop_d10(void *a)
{
}

void nv_noop_d1a(void *a)
{
}
