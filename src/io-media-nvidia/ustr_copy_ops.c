/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
typedef unsigned short uchar16;
struct ustr {
    uchar16 *p;
};
const uchar16 *ustr_data(const struct ustr *s) __asm__("FUN_080ba500");
struct ustr *ustr_assign_n(struct ustr *s, const uchar16 *p, unsigned n) __asm__("FUN_080baa60");
struct ustr *ustr_append_n(struct ustr *s, const uchar16 *p, unsigned n) __asm__("FUN_080baf80");
void ustr_op_bb740(struct ustr *s) __asm__("FUN_080bb740");
void ustr_op_bb7c0(struct ustr *s) __asm__("FUN_080bb7c0");

struct ustr *ustr_assign_copy(struct ustr *s, const struct ustr *o) __asm__("FUN_080b99e0");
struct ustr *ustr_append_copy(struct ustr *s, const struct ustr *o) __asm__("FUN_080b9a20");
struct ustr *ustr_call_bb740(struct ustr *s) __asm__("FUN_080b9a60");
struct ustr *ustr_call_bb7c0(struct ustr *s) __asm__("FUN_080b9a80");

static inline unsigned u16len(const uchar16 *p)
{
    const uchar16 *e = p;
    while (*e)
        e++;
    return e - p;
}

struct ustr *ustr_assign_copy(struct ustr *s, const struct ustr *o)
{
    const uchar16 *p = ustr_data(o);
    ustr_assign_n(s, p, u16len(p));
    return s;
}

struct ustr *ustr_append_copy(struct ustr *s, const struct ustr *o)
{
    const uchar16 *p = ustr_data(o);
    ustr_append_n(s, p, u16len(p));
    return s;
}

struct ustr *ustr_call_bb740(struct ustr *s)
{
    ustr_op_bb740(s);
    return s;
}

struct ustr *ustr_call_bb7c0(struct ustr *s)
{
    ustr_op_bb7c0(s);
    return s;
}
