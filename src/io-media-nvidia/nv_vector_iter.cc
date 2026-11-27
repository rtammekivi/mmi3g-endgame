/* asmtree-cflags: -O0 -fomit-frame-pointer -nopad */
struct elem8 {
    int a;
    int b;
};

struct iter {
    struct elem8 *p;
};

struct vec {
    struct elem8 *start;
    struct elem8 *finish;
    struct elem8 *end;
};

void iter_base_init(struct iter *it) __asm__("FUN_08063d10");

struct iter vec_begin(struct vec *v) __asm__("FUN_0806376c");
void iter_ctor(struct iter *it, struct elem8 *const *p) __asm__("FUN_0806379c");
struct iter vec_end(struct vec *v) __asm__("FUN_080637c0");
int iter_diff(const struct iter *a, const struct iter *b) __asm__("FUN_080637f0");
struct elem8 *const *iter_base(const struct iter *it) __asm__("FUN_0806382c");

struct iter vec_begin(struct vec *v)
{
    struct iter r;
    struct elem8 *t;

    iter_ctor(&r, (t = v->start, &t));
    return r;
}

void iter_ctor(struct iter *it, struct elem8 *const *p)
{
    iter_base_init(it);
    it->p = *p;
}

struct iter vec_end(struct vec *v)
{
    struct iter r;
    struct elem8 *t;

    iter_ctor(&r, (t = v->finish, &t));
    return r;
}

int iter_diff(const struct iter *a, const struct iter *b)
{
    return *iter_base(a) - *iter_base(b);
}

struct elem8 *const *iter_base(const struct iter *it)
{
    return &it->p;
}
