/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo trace_9ee4 __asm__("d_09cfd484");
extern const char msg_9ee4_1[] __asm__("s_0966411c");
extern const unsigned int crcInit_9ee4[] __asm__("d_09a5a024");
extern "C" int F08825314(void *) __asm__("FUN_08825314");

struct CrcObj9ee4 {
    int m_0;
    int m_4;
    unsigned int m_8;
    void reset() { m_8 = crcInit_9ee4[m_4]; }
    void update(unsigned char b) __asm__("FUN_08c7cdf4");
};

struct StrData9ee4 {
    int m_0;
    int m_4;
    unsigned int m_len;
    int m_c;
    char m_10;
    char m_str[1];
};

struct Str9ee4 {
    StrData9ee4 *m_d;
    const char *c_str() const { return m_d->m_str; }
    unsigned int length() const { return m_d->m_len; }
};

struct PhoneItem9ee4 {
    char m_0[12];
    Str9ee4 m_c;
    unsigned int m_10;
};

struct PhoneList9ee4 {
    int m_count;
    int size() const { return m_count; }
    const PhoneItem9ee4 *at(int i) const __asm__("FUN_085be020");
};

struct Entry9ee4 {
    char m_0[32];
    Str9ee4 m_20;
    int m_24;
    Str9ee4 m_28;
    char m_2c[56 - 0x2c];
    PhoneList9ee4 m_38;
};

struct Sub2fc_9ee4 {
    int m_0;
    void *m_4;
    int m_8;
    CrcObj9ee4 *m_c;
};

class C08839ee4 {
public:
    unsigned int calcCRC(const Entry9ee4 &entry) __asm__("FUN_08839ee4");

private:
    void addByte(unsigned char b) { m_2fc.m_c->update(b); }
    char m_0[0x2fc];
    Sub2fc_9ee4 m_2fc;
};

unsigned int C08839ee4::calcCRC(const Entry9ee4 &entry)
{
    CHBTrace trace(&trace_9ee4);
    if (trace.isEnabled(64))
        trace.debug(msg_9ee4_1, F08825314(m_2fc.m_4));
    m_2fc.m_c->reset();
    const char *s = entry.m_28.c_str();
    for (unsigned int k = 0; k < entry.m_28.length() + 1; k++)
        addByte((unsigned char)s[k]);
    s = entry.m_20.c_str();
    unsigned int i;
    for (i = 0; i < entry.m_20.length() + 1; i++)
        addByte((unsigned char)s[i]);
    for (int j = 0; j < entry.m_38.size(); j++) {
        s = entry.m_38.at(j)->m_c.c_str();
        for (i = 0; i < entry.m_38.at(j)->m_c.length() + 1; i++)
            addByte((unsigned char)s[i]);
        addByte((unsigned char)(entry.m_38.at(j)->m_10 & 0xff));
        addByte((unsigned char)((entry.m_38.at(j)->m_10 >> 8) & 0xff));
        addByte((unsigned char)((entry.m_38.at(j)->m_10 >> 16) & 0xff));
        addByte((unsigned char)((entry.m_38.at(j)->m_10 >> 24) & 0xff));
    }
    return m_2fc.m_c->m_8;
}
