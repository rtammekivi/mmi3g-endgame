/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CVMValueC1Ev=0x0807dd08 _ZN8CVMValueC1ERKS_=0x0807d454 _ZN8CVMValueD1Ev=0x0807d524 */
#include "CHBTrace.h"

extern const CHBTraceInfo ti0843490c __asm__("d_09cdbf9c");
extern const char fmt1_0843490c[] __asm__("s_09516b08");
extern const char fmt2_0843490c[] __asm__("s_09516b74");
extern const char fmt3_0843490c[] __asm__("s_09516bdc");

struct CVMRect0843490c {
    short m_0;
    short m_2;
    short m_4;
    short m_6;
};

struct CVMValue {
    char m_0[24];
    CVMValue();
    CVMValue(const CVMValue &v);
    ~CVMValue();
};

struct CVMPersistency {
    int set(unsigned char src, unsigned char sink, const int &feature, CVMValue v) __asm__("FUN_0842e818");
};

int rect0843490c(char *, const CVMRect0843490c &) __asm__("FUN_0847a8dc");
void apply0843490c(char *, const int &) __asm__("FUN_08434618");

class CVideoConnection {
public:
    void setVideoRect(const CVMRect0843490c &r) __asm__("FUN_0843490c");

private:
    CVMPersistency *m_persistency;
    unsigned char m_src;
    unsigned char m_sink;
};

void CVideoConnection::setVideoRect(const CVMRect0843490c &r)
{
    CHBTrace trace(&ti0843490c);
    if (m_persistency) {
        CVMValue value;
        rect0843490c(value.m_0 + 4, r);
        unsigned char src = m_src;
        unsigned char sink = m_sink;
        int feature = 5;
        int ok = m_persistency->set(src, sink, feature, value);
        if (ok) {
            trace.info(fmt1_0843490c, m_src, m_sink, r.m_0, r.m_2, r.m_4, r.m_6);
            apply0843490c((char *)this, 5);
        } else
            trace.error(fmt2_0843490c, m_src, m_sink, r.m_0, r.m_2, r.m_4, r.m_6);
    } else
        trace.error(fmt3_0843490c);
}
