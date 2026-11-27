/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: sprintf=0x08045aec _ZNSs12_M_leak_hardEv=0x08045af8 _ZNSs7reserveEj=0x0804551c _ZNSs7replaceEjjPKcj=0x080454ec _ZNSs7replaceEN9__gnu_cxx17__normal_iteratorIPcSsEES2_jc=0x080451b0 */
typedef unsigned short uchar16;
struct ustr {
    uchar16 *p;
};
struct sstr {
    char *p;
};
struct srep {
    unsigned size, cap;
    int ref;
};
extern const char s_fmt_u[] __asm__("s_082a6d78");
extern const char s_fmt_d[] __asm__("s_082a6d7c");
int sprintf(char *buf, const char *fmt, ...);
void str_assign(struct ustr *s, const char *c) __asm__("FUN_080b72e0");
void str_assign_b(struct ustr *s, const char *c) __asm__("FUN_080b7360");
void sstr_leak_hard(struct sstr *s) __asm__("_ZNSs12_M_leak_hardEv");
void sstr_reserve(struct sstr *s, unsigned n) __asm__("_ZNSs7reserveEj");
void sstr_replace(struct sstr *s, unsigned pos, unsigned n1, const char *p, unsigned n2) __asm__("_ZNSs7replaceEjjPKcj");
void sstr_replace_aux(struct sstr *s, char *b, char *e, unsigned n, char c) __asm__("_ZNSs7replaceEN9__gnu_cxx17__normal_iteratorIPcSsEES2_jc");

struct ustr *ustr_from_uint(struct ustr *s, unsigned v) __asm__("FUN_080b85c0");
struct ustr *ustr_from_uint_b(struct ustr *s, unsigned v) __asm__("FUN_080b8600");
struct ustr *ustr_from_int(struct ustr *s, int v) __asm__("FUN_080b8640");
struct ustr *ustr_from_int_b(struct ustr *s, int v) __asm__("FUN_080b8680");

struct ustr *ustr_from_uint(struct ustr *s, unsigned v)
{
    char buf[32];
    sprintf(buf, s_fmt_u, v);
    str_assign(s, buf);
    return s;
}

struct ustr *ustr_from_uint_b(struct ustr *s, unsigned v)
{
    char buf[32];
    sprintf(buf, s_fmt_u, v);
    str_assign_b(s, buf);
    return s;
}

struct ustr *ustr_from_int(struct ustr *s, int v)
{
    char buf[32];
    sprintf(buf, s_fmt_d, v);
    str_assign(s, buf);
    return s;
}

struct ustr *ustr_from_int_b(struct ustr *s, int v)
{
    char buf[32];
    sprintf(buf, s_fmt_d, v);
    str_assign_b(s, buf);
    return s;
}
