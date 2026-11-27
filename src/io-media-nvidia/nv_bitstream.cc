/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
extern const unsigned gv_mask[] __asm__("d_082bec08");

struct gv_bits {
    const unsigned char *start;
    const unsigned char *ptr;
    int left;
    unsigned bits;
    unsigned cur;
    unsigned next;
    unsigned val;

    void skip(unsigned n) __asm__("FUN_082315a0");
    int consumed();
    void reset(const unsigned char *p, int n);
};

void gv_bits::skip(unsigned n)
{
top:
    if (n == 0)
        return;
    if (bits && n <= bits) {
        bits -= n;
        return;
    }
    if (n <= 32) {
        cur = ptr[0] << 24 | ptr[1] << 16 | ptr[2] << 8 | ptr[3];
        ptr += 4;
        left -= 4;
        bits = bits - n + 32;
        return;
    }
    n -= bits;
    skip(bits);
    bits = 0;
    ptr += n / 8;
    n %= 8;
    goto top;
}

int gv_bits::consumed()
{
    return (ptr - start) * 8 - bits;
}

void gv_bits::reset(const unsigned char *p, int n)
{
    ptr = p;
    start = p;
    left = n;
    bits = 0;
    cur = 0;
    next = 0;
    val = 0;
}

struct gv_wbits {
    unsigned char *start;
    unsigned char *ptr;
    int size;
    unsigned used;
    int free;
    unsigned acc;

    gv_wbits(unsigned char *p, int n);
    ~gv_wbits();
    void put(unsigned n, unsigned v);
    unsigned count();
    void reset(unsigned char *p, int n);
};

gv_wbits::gv_wbits(unsigned char *p, int n)
{
    start = p;
    ptr = p;
    size = n;
    used = 0;
    free = 32;
    acc = 0;
}

gv_wbits::~gv_wbits()
{
}

void gv_wbits::put(unsigned n, unsigned v)
{
    used += n;
    v &= gv_mask[n];
    free -= n;
    if (free >= 0) {
        acc |= v << free;
        if (free == 0) {
            ptr[0] = acc >> 24;
            ptr[1] = acc >> 16;
            ptr[2] = acc >> 8;
            ptr[3] = acc;
            ptr += 4;
            acc = 0;
            free += 32;
        }
    } else {
        acc |= v >> -free;
        ptr[0] = acc >> 24;
        ptr[1] = acc >> 16;
        ptr[2] = acc >> 8;
        ptr[3] = acc;
        free += 32;
        ptr += 4;
        acc = v << free;
    }
}

unsigned gv_wbits::count()
{
    return used;
}

void gv_wbits::reset(unsigned char *p, int n)
{
    ptr = p;
    used = 0;
    acc = 0;
    start = p;
    size = n;
    free = 32;
}

struct gv_bbits {
    const unsigned char *buf;
    unsigned size;
    unsigned bitpos;
    unsigned bytepos;
    int left;

    gv_bbits(const unsigned char *p, unsigned n);
    ~gv_bbits();
    unsigned get(unsigned n) __asm__("FUN_082318a0");
    void skip(unsigned n);
    void align();
    unsigned tell();
    unsigned show(unsigned n);
    void reset(const unsigned char *p, unsigned n);
    int seek(unsigned n);
};

gv_bbits::gv_bbits(const unsigned char *p, unsigned n)
{
    buf = p;
    size = n;
    bitpos = 0;
    bytepos = 0;
    left = 8;
}

gv_bbits::~gv_bbits()
{
}

__asm__(".global FUN_08231840\n.global FUN_08231880\n.set FUN_08231840, _ZN8gv_bbitsC1EPKhj\n"
        ".set FUN_08231880, _ZN8gv_bbitsD1Ev");
