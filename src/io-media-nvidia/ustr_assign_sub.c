/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZSt20__throw_out_of_rangePKc=0x08045cf0 */
typedef unsigned short uchar16;
struct ustr {
    uchar16 *p;
};
struct ustr_rep {
    unsigned len;
    unsigned cap;
    int ref;
};
void throw_out_of_range(const char *s) __asm__("_ZSt20__throw_out_of_rangePKc");
extern const char s_assign[] __asm__("s_082a6d60");
struct ustr *ustr_assign_buf(struct ustr *s, const uchar16 *p, unsigned n) __asm__("FUN_080baa60");

static inline struct ustr_rep *ustr_rep(const struct ustr *s)
{
    return (struct ustr_rep *)s->p - 1;
}

struct ustr *ustr_assign_sub(struct ustr *s, const struct ustr *str, unsigned pos, unsigned n) __asm__("FUN_080bb740");
struct ustr *ustr_assign_sub(struct ustr *s, const struct ustr *str, unsigned pos, unsigned n)
{
    const unsigned strsize = ustr_rep(str)->len;
    unsigned newsize;

    if (pos > strsize)
        throw_out_of_range(s_assign);
    {
        const unsigned rest = strsize - pos;
        const _Bool testn = !(rest <= n);
        newsize = testn ? n : rest;
    }
    return ustr_assign_buf(s, str->p + pos, newsize);
}
