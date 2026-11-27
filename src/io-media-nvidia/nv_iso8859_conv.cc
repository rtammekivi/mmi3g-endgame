/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c _ZdaPv=0x08045984 */
extern "C" int atexit(void (*f)(void));
extern "C" void *_Znaj(unsigned int n);
extern "C" void _ZdaPv(void *p);

struct gv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern gv_trace gv_trace_obj __asm__("d_083807ac");
extern char gv_trace_guard __asm__("d_0838079c");

void gv_trace_nop(gv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080acae0");
void gv_trace_tcf(void) __asm__("FUN_082313c0");

static inline gv_trace *gv_trace_get(void)
{
    if (__builtin_expect(gv_trace_guard == 0, 0)) {
        gv_trace *t = &gv_trace_obj;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = (char *)_Znaj(0x2000);
        gv_trace_guard = 1;
        atexit(gv_trace_tcf);
    }
    return &gv_trace_obj;
}

extern const char gv_s_bad_part[] __asm__("s_082bcb30");
extern const unsigned short gv_iso_tab[] __asm__("d_082bcbac");
extern const unsigned gv_mask[] __asm__("d_082bec08");

struct gv_item;
struct gv_entry;
struct gv_vec {
    gv_item *begin;
    gv_item *end;
};

gv_entry *gv_entry_create(gv_vec *v, void *b) __asm__("FUN_0822f0c0");

int gv_entry_get(gv_vec *v, void *b, gv_entry **out) __asm__("FUN_08231220");
int gv_entry_get(gv_vec *v, void *b, gv_entry **out)
{
    if (!out)
        return 0x8000000e;
    *out = 0;
    if (v->begin != v->end)
        if (b) {
            *out = gv_entry_create(v, b);
            return 0;
        }
    return 0x8000000f;
}

struct gv_wrep {
    unsigned len;
    unsigned cap;
    int refcount;
    bool leaked() const { return refcount < 0; }
};

struct gv_wstr {
    unsigned short *p;

    void resize(unsigned n, unsigned short c) __asm__("FUN_080ba9a0");
    void leak_hard() __asm__("FUN_080afe00");
    gv_wrep *rep() { return &((gv_wrep *)p)[-1]; }
    unsigned short &operator[](unsigned i)
    {
        if (!rep()->leaked())
            leak_hard();
        return p[i];
    }
};

int gv_iso8859_to_ucs2(int part, const unsigned char *s, unsigned n, gv_wstr *out) __asm__("FUN_08231280");
int gv_iso8859_to_ucs2(int part, const unsigned char *s, unsigned n, gv_wstr *out)
{
    unsigned idx = part - 1;
    if (__builtin_expect(idx > 15 || part == 12, 0)) {
        gv_trace_nop(gv_trace_get(), 3, gv_s_bad_part);
        return 0x8000000a;
    }
    out->resize(n, 0);
    for (unsigned i = 0; i < n; i++)
        (*out)[i] = gv_iso_tab[idx * 256 + s[i]];
    return 0;
}

void gv_trace_tcf(void)
{
    if (gv_trace_obj.buf)
        _ZdaPv(gv_trace_obj.buf);
}

struct gv_bits {
    const unsigned char *start;
    const unsigned char *ptr;
    int left;
    unsigned bits;
    unsigned cur;
    unsigned next;
    unsigned val;

    gv_bits(const unsigned char *p, int n);
    ~gv_bits();
    unsigned get(unsigned n) __asm__("FUN_08231480");
    unsigned show(unsigned n) __asm__("FUN_08231520");
};

gv_bits::gv_bits(const unsigned char *p, int n)
{
    start = p;
    ptr = p;
    left = n;
    bits = 0;
    cur = 0;
    next = 0;
    val = 0;
}

gv_bits::~gv_bits()
{
}
