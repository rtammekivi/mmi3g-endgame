/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 __tcf_0=0x08957838 atexit=0x0804bfac _ZGVZ7hexTextPKcE3hex=0x09d051ec _ZGVZ7hexTextPKcE8byteText=0x09d051e4 _ZZ7hexTextPKcE3hex=0x09d051f4 _ZZ7hexTextPKcE8byteText=0x09d051f8 __tcf_1=0x08957c78 */
#include "CSDARSTunerPresCtrl.h"

extern const CHBTraceInfo tracePrintStream __asm__("d_09d04f1c");
extern const char sStreamSize[] __asm__("s_096e7d98");
extern const char sFormat[] __asm__("s_096e7da8");
extern const char sFormat2[] __asm__("s_096e7db0");
extern const char sFormat3[] __asm__("s_096e7db4");

const CHBString &hexText(const char *text) __asm__("FUN_08957854");
void printStream(const CByteStream &stream) __asm__("FUN_089576f0");

void printStream(const CByteStream &stream)
{
    CHBTrace trace(&tracePrintStream);
    const unsigned char *data = stream.data();
    CHBString byteText;
    CHBString line;
    if (trace.isEnabled(64))
        trace.debug(sStreamSize, stream.size());
    unsigned i;
    for (i = 0; i < stream.size(); ++i) {
        byteText.format(sFormat, data[i]);
        line.append(byteText);
        if ((i + 1) % 20 == 0) {
            if (trace.isEnabled(64))
                trace.debug(sFormat2, line.c_str());
            line.truncate(0);
        }
    }
    if (i != 0 && i % 20 != 0 && trace.isEnabled(64))
        trace.debug(sFormat2, line.c_str());
}

const CHBString &hexText(const char *text)
{
    static CHBString hex;
    static CHBString byteText;
    hex.truncate(0);
    for (int i = 0; i < 100; ++i) {
        if (text[i] == 0)
            break;
        byteText.format(sFormat3, (unsigned char)text[i]);
        hex.append(byteText);
    }
    return hex;
}
