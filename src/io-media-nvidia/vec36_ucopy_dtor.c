/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdlPv=0x08045420 */
struct e36 {
    int a[9];
};

struct it36 {
    struct e36 *cur;
};

void op_delete(void *p) __asm__("_ZdlPv");

static inline int it36_ne(const struct it36 *x, const struct it36 *y)
{
    return x->cur != y->cur;
}

static inline void it36_inc(struct it36 *x)
{
    ++x->cur;
}

static inline const struct e36 *it36_deref(const struct it36 *x)
{
    return x->cur;
}

static inline void construct36(struct e36 *p, const struct e36 *v)
{
    if (p)
        *p = *v;
}

struct e36 *ucopy36_b(struct it36 first, struct it36 last, struct e36 *result) __asm__("FUN_080b5680");
void obj_dtor(void **p) __asm__("FUN_080b56e0");
void obj_ddtor(void **p) __asm__("FUN_080b5700");

struct e36 *ucopy36_b(struct it36 first, struct it36 last, struct e36 *result)
{
    struct e36 *cur = result;

    for (; it36_ne(&first, &last); it36_inc(&first), ++cur)
        construct36(cur, it36_deref(&first));
    __asm__("" : : "m"(first));
    return cur;
}

void obj_dtor(void **p)
{
    *p = (void *)0x082a689c;
}

void obj_ddtor(void **p)
{
    *p = (void *)0x082a689c;
    op_delete(p);
}
