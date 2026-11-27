/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct e32 {
    int a[8];
};

struct e36 {
    int a[9];
};

struct it32 {
    struct e32 *cur;
};

struct it36 {
    struct e36 *cur;
};

static inline int it32_ne(const struct it32 *x, const struct it32 *y)
{
    return x->cur != y->cur;
}

static inline void it32_inc(struct it32 *x)
{
    ++x->cur;
}

static inline const struct e32 *it32_deref(const struct it32 *x)
{
    return x->cur;
}

static inline void construct32(struct e32 *p, const struct e32 *v)
{
    if (p)
        *p = *v;
}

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

struct e32 *ucopy32_a(struct it32 first, struct it32 last, struct e32 *result) __asm__("FUN_080b5520");
struct e36 *ucopy36_a(struct it36 first, struct it36 last, struct e36 *result) __asm__("FUN_080b5580");

struct e32 *ucopy32_a(struct it32 first, struct it32 last, struct e32 *result)
{
    struct e32 *cur = result;

    for (; it32_ne(&first, &last); it32_inc(&first), ++cur)
        construct32(cur, it32_deref(&first));
    __asm__("" : : "m"(first));
    return cur;
}

struct e36 *ucopy36_a(struct it36 first, struct it36 last, struct e36 *result)
{
    struct e36 *cur = result;

    for (; it36_ne(&first, &last); it36_inc(&first), ++cur)
        construct36(cur, it36_deref(&first));
    __asm__("" : : "m"(first));
    return cur;
}
