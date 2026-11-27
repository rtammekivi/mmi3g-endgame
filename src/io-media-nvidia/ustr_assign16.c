/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
typedef unsigned short uchar16;
struct ustr {
    uchar16 *p;
};
struct urep {
    unsigned size, cap;
    int ref;
};
void ustr_clear(struct ustr *s) __asm__("FUN_080ba520");
struct ustr *ustr_assign_n(struct ustr *s, const uchar16 *p, unsigned n) __asm__("FUN_080baa60");
struct ustr *ustr_assign16(struct ustr *s, const uchar16 *p) __asm__("FUN_080b7ea0");

struct ustr *ustr_assign16(struct ustr *s, const uchar16 *p)
{
    if (p) {
        const uchar16 *e = p;
        while (*e)
            e++;
        ustr_assign_n(s, p, e - p);
    } else
        ustr_clear(s);
    return s;
}
