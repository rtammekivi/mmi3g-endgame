/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: strlen=0x08045d20 */
typedef unsigned short uchar16;
struct ustr {
    uchar16 *p;
};
unsigned strlen(const char *s);
void ustr_clear(struct ustr *s) __asm__("FUN_080ba520");
void ustr_reserve(struct ustr *s, unsigned n) __asm__("FUN_080bab80");
void ustr_replace(struct ustr *s, uchar16 *b, uchar16 *e, unsigned n, uchar16 c) __asm__("FUN_080bad60");
struct ustr *str_assign(struct ustr *s, const char *c) __asm__("FUN_080b72e0");

struct ustr *str_assign(struct ustr *s, const char *c)
{
    ustr_clear(s);
    ustr_reserve(s, strlen(c));
    while (*c) {
        uchar16 ch = (unsigned char)*c++;
        uchar16 *p = s->p;
        unsigned *l = (unsigned *)p - 3;
        ustr_replace(s, p + *l, p + *l, 1, ch);
    }
    return s;
}
