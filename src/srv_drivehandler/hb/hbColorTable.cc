/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9V08076fb8C1Ei=0x08054680 _ZN9V08076fb8D1Ev=0x08054264 _ZN12HBColorTable5writeEP6HBSinki=0x0805d930 _ZN12HBColorTable3setEjhhh=0x0805de5c */
struct V08076fe4 {
    virtual ~V08076fe4();
};

struct V08076fe8 {
    virtual ~V08076fe8();
};

struct V08076fb8 : V08076fe4, V08076fe8 {
    V08076fb8(int n);
    virtual ~V08076fb8();
    int m_d[4];
};

V08076fe8 &operator<<(V08076fe8 &s, const unsigned char &c) __asm__("FUN_0805244a");

struct HBSink {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void put(int id, V08076fb8 &buf);
};

struct HBColor {
    int m_0;
    char r;
    char g;
    char b;
};

extern HBColor hbNoColor __asm__("d_080807a4");

class HBColorTable {
public:
    int write(HBSink *s, int id);
    bool set(unsigned i, unsigned char r, unsigned char g, unsigned char b);
    HBColor *const &at(int i) __asm__("FUN_0804b394");
    HBColor *get(unsigned i) __asm__("FUN_0805dda8");

    int m_count;
    int m_4;
    int m_8;
    int m_12;
    int m_written;
    int m_valid;
};

int HBColorTable::write(HBSink *s, int id)
{
    int n = m_count;
    V08076fb8 buf(n * 3 + 1);
    int valid;
    if (m_valid != 0)
        valid = 1;
    else
        valid = 0;
    buf << (unsigned char)valid;
    for (short i = 0; i < n; i++) {
        HBColor *c = at(i);
        if (c)
            buf << c->r << c->g << c->b;
    }
    s->put(id, buf);
    m_written = 1;
    return 1;
}

bool HBColorTable::set(unsigned i, unsigned char r, unsigned char g, unsigned char b)
{
    HBColor *c = get(i);
    bool missing = c == &hbNoColor;
    bool found = !missing;
    if (found) {
        char *p = &c->r;
        *p++ = r;
        *p++ = g;
        *p = b;
    }
    return found;
}
