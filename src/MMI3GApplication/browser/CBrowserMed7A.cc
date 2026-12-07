/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct BrowserMed7Pre {
    char m_0[60];
};

struct BrowserMed7Sub {
    char m_0[44];
    int m_44;
};

class BrowserMed7 : public BrowserMed7Pre, public BrowserMed7Sub {
public:
    virtual void vf0();
    void setC0000005(int v) __asm__("FUN_08390210");
    void notify(unsigned id) __asm__("FUN_0838fd7c");

private:
    int &word(int off) { return *(int *)((char *)this + off); }
};

void BrowserMed7::setC0000005(int v)
{
    if (word(224) != 2 || m_44 != v) {
        m_44 = v;
        notify(0xc0000005);
    }
}

#include "CHBString.h"

struct ExtMed7Info {
    int m_0;
    int m_4;
    CHBString m_8;
    int m_12;
    int m_16;
};

extern const char fmt085d0584[] __asm__("s_0958b628");
CHBString f085d0584(const ExtMed7Info *p) __asm__("FUN_085d0584");

CHBString f085d0584(const ExtMed7Info *p)
{
    CHBString r;
    r.format(fmt085d0584, p->m_0, p->m_4, p->m_8.c_str(), p->m_12, p->m_16);
    return r;
}
