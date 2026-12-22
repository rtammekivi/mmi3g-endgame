/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CHBString.h"

class CHBMessageStream {
public:
    const unsigned char *data() const __asm__("FUN_0807d964");
    unsigned size() const { return m_size; }

private:
    int m_0[4];
    unsigned m_size;
};

class CNavStreamConverter {
public:
    void toHexString(const CHBMessageStream &stream, CHBString &text) __asm__("FUN_085ce958");
};

extern const CHBTraceInfo traceToHexString __asm__("d_09ce172c");
extern const char sHexDigits[] __asm__("s_0958b260");
extern const char sEmpty[] __asm__("s_0958b270");
extern const char sConverted[] __asm__("s_0958b274");

void CNavStreamConverter::toHexString(const CHBMessageStream &stream, CHBString &text)
{
    CHBTrace trace(&traceToHexString);
    const unsigned char *data = stream.data();
    text = sEmpty;
    char digits[3];
    digits[2] = 0;
    for (unsigned i = 0; i < stream.size(); i++) {
        digits[0] = sHexDigits[data[i] >> 4];
        digits[1] = sHexDigits[data[i] & 15];
        text.append(CHBString(digits));
    }
    if (trace.isEnabled(64))
        trace.debug(sConverted, text.c_str());
}
