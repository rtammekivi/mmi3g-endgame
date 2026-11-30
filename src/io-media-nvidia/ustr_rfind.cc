/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
typedef unsigned short uchar16;
struct ustr {
    uchar16 *p;
};
struct ustr_rep {
    unsigned len;
    unsigned cap;
    int ref;
};

static inline const ustr_rep *ustr_rep_of(const ustr *s)
{
    return (const ustr_rep *)s->p - 1;
}

static inline bool ustr_eq(const uchar16 &a, const uchar16 &b)
{
    return a == b;
}

unsigned ustr_rfind(const ustr *s, uchar16 c, unsigned pos) __asm__("FUN_080bd380");
unsigned ustr_rfind(const ustr *s, uchar16 c, unsigned pos)
{
    unsigned size = ustr_rep_of(s)->len;
    if (size) {
        unsigned xpos = size - 1;
        if (xpos > pos)
            xpos = pos;
        for (++xpos; xpos-- > 0;)
            if (ustr_eq(s->p[xpos], c))
                return xpos;
    }
    return (unsigned)-1;
}
