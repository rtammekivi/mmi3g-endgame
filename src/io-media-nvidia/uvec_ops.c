/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memmove=0x080450d8 _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
struct uvec {
    unsigned *b, *e, *c;
};

struct str_rep {
    int len;
    int cap;
    int ref;
};

void *memmove(void *d, const void *s, unsigned n);
void *node_alloc(unsigned n) __asm__("_ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj");
void node_free(void *p, unsigned n) __asm__("_ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj");
void f_080ba480(void *a, void *b) __asm__("FUN_080ba480");
void sv_dtor(void *v) __asm__("FUN_080ad0a0");
void str_mutate(char **s, unsigned pos, unsigned len1, unsigned len2) __asm__("FUN_080afe40");
extern char sv_obj[] __asm__("d_08380f90");

int sv_reg0(void *a, void *b) __asm__("FUN_080afbc0");
int sv_reg0(void *a, void *b)
{
    f_080ba480(b, a);
    return 0;
}

int sv_reg4_080afbe0(char *a, void *b)
{
    f_080ba480(b, a + 4);
    return 0;
}

int sv_reg8_080afc00(char *a, void *b)
{
    f_080ba480(b, a + 8);
    return 0;
}

void sv_tcf(void) __asm__("FUN_080afc20");
void sv_tcf(void)
{
    sv_dtor(sv_obj);
}

unsigned *uvec_erase_range(struct uvec *v, unsigned *first, unsigned *last) __asm__("FUN_080afc40");
unsigned *uvec_erase_range(struct uvec *v, unsigned *first, unsigned *last)
{
    int n;

    memmove(first, last, (v->e - last) * sizeof(unsigned));
    n = last - first;
    {
        unsigned *e = v->e;
        v->e = e - n;
    }
    return first;
}

static inline void uvec_dealloc(unsigned *p, int n)
{
    if (n != 0)
        node_free(p, n * sizeof(unsigned));
}

void uvec_insert_aux(struct uvec *v, unsigned *pos, const unsigned *x) __asm__("FUN_080afc80");
void uvec_insert_aux(struct uvec *v, unsigned *pos, const unsigned *x)
{
    if (v->e != v->c) {
        unsigned *e = v->e;
        unsigned *em1 = e - 1;
        unsigned xc;
        int n;

        if (e != 0)
            *e = *em1;
        v->e = e + 1;
        xc = *x;
        n = em1 - pos;
        memmove(e - n, pos, n * sizeof(unsigned));
        *pos = xc;
    } else {
        unsigned old = v->e - v->b;
        unsigned len = old != 0 ? 2 * old : 1;
        unsigned *start = len != 0 ? node_alloc(len * sizeof(unsigned)) : 0;
        unsigned *fin;
        unsigned *b;
        unsigned *e;

        b = v->b;
        memmove(start, b, (pos - b) * sizeof(unsigned));
        fin = start + (pos - b);
        if (fin != 0)
            *fin = *x;
        ++fin;
        e = v->e;
        memmove(fin, pos, (e - pos) * sizeof(unsigned));
        fin = fin + (e - pos);
        uvec_dealloc(v->b, v->c - v->b);
        v->b = start;
        v->e = fin;
        v->c = start + len;
    }
}

static inline _Bool ptr_ne(unsigned *const *a, unsigned *const *b)
{
    return *a != *b;
}

unsigned *uvec_erase(struct uvec *v, unsigned *pos) __asm__("FUN_080afda0");
unsigned *uvec_erase(struct uvec *v, unsigned *pos)
{
    unsigned *p1 = pos + 1;

    if (__builtin_expect(ptr_ne(&p1, &v->e), 0))
        memmove(pos, p1, (v->e - p1) * sizeof(unsigned));
    --v->e;
    return pos;
}

void str_leak_hard(char **s) __asm__("FUN_080afe00");
void str_leak_hard(char **s)
{
    if (__builtin_expect(((struct str_rep *)*s - 1)->ref > 0, 0))
        str_mutate(s, 0, 0, 0);
    ((struct str_rep *)*s - 1)->ref = -1;
}
