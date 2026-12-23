/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-irc/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x080689dc _ZN8CHBTraceD1Ev=0x08068990 _ZN9V08076fb8C1Ei=0x08069dd8 _ZN9V08076fb8D1Ev=0x08069a30 _ZN12HBColorTable5writeEP6HBSinki=0x0806c900 _ZN12HBColorTable3setEjhhh=0x0806c9f0 */
#include "CHBTrace.h"

struct V08076fe4 {
    virtual ~V08076fe4();
};

struct V08076fe8 {
    virtual ~V08076fe8();
};

struct V08076fb8 : V08076fe4, V08076fe8 {
    V08076fb8(int n);
    virtual ~V08076fb8();
    int m_4;
    int m_8;
    int m_size;
    int m_position;
};

V08076fe8 &operator<<(V08076fe8 &s, const unsigned char &c) __asm__("FUN_080694b6");

V08076fe4 &operator>>(V08076fe4 &s, unsigned char &c) __asm__("FUN_08069498");
void hbSlogf(int code, int severity, const char *fmt, ...) __asm__("FUN_0806b1dc");
extern const CHBTraceInfo persistenceTrace __asm__("d_080763ec");

struct HBSink {
    virtual void v0();
    virtual void v1();
    virtual void get(int id, V08076fb8 &buf);
    virtual void put(int id, V08076fb8 &buf);
};

struct HBColor {
    int m_0;
    char r;
    char g;
    char b;
};

extern HBColor hbNoColor __asm__("d_080763e0");

class HBColorTable {
public:
    int write(HBSink *s, int id);
    int read(HBSink *s, int id) __asm__("FUN_0806ca3c");
    bool set(unsigned i, unsigned char r, unsigned char g, unsigned char b);
    HBColor *const &at(int i) __asm__("FUN_08061ea0");
    HBColor *get(unsigned i) __asm__("FUN_0806c9c4");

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

int HBColorTable::read(HBSink *s, int id)
{
    CHBTrace trace(&persistenceTrace);
    const unsigned short n = m_count;
    const int expected = n * 3 + 1;
    V08076fb8 buf(expected);
    s->get(id, buf);
    m_written = 0;
    if (buf.m_size == expected) {
        buf.m_position = 0;
        unsigned char valid = 0;
        buf >> valid;
        m_valid = valid == 1;
        for (unsigned int i = 0; i < n; i++) {
            unsigned char r = 0;
            unsigned char g = 0;
            unsigned char b = 0;
            buf >> r >> g >> b;
            set(i, r, g, b);
        }
        m_written = 1;
    } else if (buf.m_size == 0) {
        hbSlogf(0, 5, "Binary persistence for '%s' is empty.", id);
        trace.info("Binary persistence for '%s' is empty.", id);
    } else {
        while (0) { }
        unsigned int found = ((unsigned)buf.m_size - 1) / 3;
        hbSlogf(0, 3, "Binary persistence for '%s' does not match: expected %d scopes, but found %d.", id, n, found);
        trace.error("Binary persistence for '%s' does not match: expected %d scopes, but found %d.", id, n, found);
        m_written = 0;
    }
    return m_written;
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
