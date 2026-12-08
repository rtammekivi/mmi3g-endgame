/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CVMValueD1Ev=0x0807d524 _ZN7CVMRectC1Ev=0x0842f0b0 */
#include "CHBTrace.h"

extern const CHBTraceInfo traceVideoConnection __asm__("d_09cdbf9c");
extern const char msgNoPersistencyRect[] __asm__("s_09516724");

struct CVMRect {
    short m_0;
    short m_2;
    short m_4;
    short m_6;
    CVMRect();
};

struct CVMValue {
    char m_0[24];
    ~CVMValue();
    int toRect(CVMRect *out) __asm__("FUN_0847a89c");
};

struct CVMPersistency {
    CVMValue get(unsigned char src, unsigned char sink, const int &feature) __asm__("FUN_0842e4f0");
};

class CVideoConnection {
public:
    CVMRect getVideoRect() __asm__("FUN_08433564");

private:
    CVMPersistency *m_persistency;
    unsigned char m_src;
    unsigned char m_sink;
};

CVMRect CVideoConnection::getVideoRect()
{
    CHBTrace trace(&traceVideoConnection);
    CVMRect rect;
    if (m_persistency) {
        CVMValue value = m_persistency->get(m_src, m_sink, 5);
        value.toRect(&rect);
    } else {
        trace.error(msgNoPersistencyRect);
    }
    return rect;
}
