/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: strlen=0x08045d20 */
typedef unsigned short uchar16;
struct ustr {
    uchar16 *p;
};
struct urep {
    unsigned size, cap, ref;
};
unsigned strlen(const char *s);
void ustr_clear(struct ustr *s) __asm__("FUN_080ba520");
uchar16 *ustr_data(struct ustr *s) __asm__("FUN_080ba500");
void ustr_resize(struct ustr *s, unsigned n, uchar16 c) __asm__("FUN_080ba9a0");
unsigned ustr_find(struct ustr *s, uchar16 c, unsigned pos) __asm__("FUN_080bae80");
int utf8_to_utf16(const char *src, uchar16 *dst, int n) __asm__("FUN_080b5be0");
struct ustr *ustr_from_utf8(struct ustr *s, const char *c) __asm__("FUN_080b7640");

struct ustr *ustr_from_utf8(struct ustr *s, const char *c)
{
    unsigned len = c ? strlen(c) : 0;
    int cap;
    if (!len)
        goto clear;
    ustr_resize(s, len + 1, 0);
    cap = ((struct urep *)s->p - 1)->cap;
    if (!utf8_to_utf16(c, ustr_data(s), cap))
        goto clear;
    ustr_resize(s, ustr_find(s, 0, 0), 0);
    return s;
clear:
    ustr_clear(s);
    return s;
}
