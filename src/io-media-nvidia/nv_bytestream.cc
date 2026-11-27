/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memcpy=0x0804524c */
extern "C" void *memcpy(void *d, const void *s, unsigned n);

struct gv_bbits {
    const unsigned char *buf;
    unsigned size;
    unsigned bitpos;
    unsigned bytepos;
    int left;

    gv_bbits(const unsigned char *p, unsigned n);
    ~gv_bbits();
    unsigned get(unsigned n) __asm__("FUN_082318a0");
    void skip(unsigned n) __asm__("FUN_08231960");
    void align();
    unsigned tell() __asm__("FUN_082319a0");
    unsigned show(unsigned n) __asm__("FUN_082319c0");
    void reset(const unsigned char *p, unsigned n);
    int seek(unsigned n);
};

void gv_bbits::skip(unsigned n)
{
    bitpos += n;
    bytepos = bitpos / 8;
    left = 8 - bitpos % 8;
}

void gv_bbits::align()
{
}

unsigned gv_bbits::tell()
{
    return bitpos;
}

unsigned gv_bbits::show(unsigned n)
{
    unsigned b = bitpos;
    unsigned y = bytepos;
    int l = left;
    unsigned v = get(n);
    bitpos = b;
    bytepos = y;
    left = l;
    return v;
}

void gv_bbits::reset(const unsigned char *p, unsigned n)
{
    buf = p;
    size = n;
    bitpos = 0;
    bytepos = 0;
    left = 8;
}

int gv_bbits::seek(unsigned n)
{
    bitpos = n;
    bytepos = n / 8;
    if (bytepos >= size)
        return 0x8000000a;
    left = 8 - n % 8;
    return 0;
}

struct gv_rbytes {
    const unsigned char *buf;
    unsigned pos;
    unsigned size;

    gv_rbytes(const unsigned char *p, unsigned n);
    ~gv_rbytes();
    unsigned char get8();
    unsigned char get16();
    unsigned get32();
    unsigned char peek8();
    unsigned char peek16();
    unsigned peek32();
    const unsigned char *data();
    unsigned length();
    void seek(unsigned n);
    unsigned tell();
    void read(void *dst, unsigned n) __asm__("FUN_08231c60");
};

gv_rbytes::gv_rbytes(const unsigned char *p, unsigned n)
{
    buf = p;
    pos = 0;
    size = n;
}

gv_rbytes::~gv_rbytes()
{
}

unsigned char gv_rbytes::get8()
{
    return buf[pos++];
}

unsigned char gv_rbytes::get16()
{
    unsigned char v = buf[pos] << 8 | buf[pos + 1];
    pos += 2;
    return v;
}

unsigned gv_rbytes::get32()
{
    unsigned v = buf[pos] << 24 | buf[pos + 1] << 16 | buf[pos + 2] << 8 | buf[pos + 3];
    pos += 4;
    return v;
}

unsigned char gv_rbytes::peek8()
{
    return buf[pos];
}

unsigned char gv_rbytes::peek16()
{
    return buf[pos] << 8 | buf[pos + 1];
}

unsigned gv_rbytes::peek32()
{
    return buf[pos] << 24 | buf[pos + 1] << 16 | buf[pos + 2] << 8 | buf[pos + 3];
}

const unsigned char *gv_rbytes::data()
{
    return buf + pos;
}

unsigned gv_rbytes::length()
{
    return size;
}

void gv_rbytes::seek(unsigned n)
{
    pos = n;
}

unsigned gv_rbytes::tell()
{
    return pos;
}

void gv_rbytes::read(void *dst, unsigned n)
{
    memcpy(dst, buf + pos, n);
    pos += n;
}

struct gv_wbytes {
    unsigned char *buf;
    unsigned pos;
    unsigned size;

    gv_wbytes(unsigned char *p, unsigned n);
    ~gv_wbytes();
    void put8(unsigned char v);
    void put16(unsigned short v);
    void put32(unsigned v);
    unsigned char *data();
    unsigned length();
    void seek(unsigned n);
    unsigned tell();
    void write(const void *src, unsigned n) __asm__("FUN_08231e20");
};

gv_wbytes::gv_wbytes(unsigned char *p, unsigned n)
{
    buf = p;
    pos = 0;
    size = n;
}

gv_wbytes::~gv_wbytes()
{
}

void gv_wbytes::put8(unsigned char v)
{
    buf[pos] = v;
    pos++;
}

void gv_wbytes::put16(unsigned short v)
{
    buf[pos] = v >> 8;
    buf[pos + 1] = v;
    pos += 2;
}

void gv_wbytes::put32(unsigned v)
{
    buf[pos] = v >> 24;
    buf[pos + 1] = v >> 16;
    buf[pos + 2] = v >> 8;
    buf[pos + 3] = v;
    pos += 4;
}

unsigned char *gv_wbytes::data()
{
    return buf + pos;
}

unsigned gv_wbytes::length()
{
    return size;
}

void gv_wbytes::seek(unsigned n)
{
    pos = n;
}

unsigned gv_wbytes::tell()
{
    return pos;
}

void gv_wbytes::write(const void *src, unsigned n)
{
    memcpy(buf + pos, src, n);
    pos += n;
}

void gv_static_init(unsigned short p) __asm__("FUN_082751a0");

void gv_static_init_9c42()
{
    gv_static_init(0x9c42);
}
