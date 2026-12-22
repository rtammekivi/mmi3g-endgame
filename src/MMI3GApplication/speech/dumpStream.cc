/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo tiStreamDump __asm__("d_09ce3038");

extern const char sStreamSize[] __asm__("s_095a35ec");
extern const char sText21a[] __asm__("s_095a35fc");
extern const char sString[] __asm__("s_095a3608");

class CHBStream {
public:
    const unsigned char *data() const __asm__("FUN_0807d964");
    unsigned size() const { return m_size; }

private:
    int m_0[4];
    unsigned m_size;
};

void dumpStream(const CHBStream &stream) __asm__("FUN_08605e08");

void dumpStream(const CHBStream &stream)
{
    CHBTrace trace(&tiStreamDump);
    const unsigned char *data = stream.data();
    CHBString entry;
    CHBString line;
    if (trace.isEnabled(64))
        trace.debug(sStreamSize, stream.size());
    unsigned i;
    for (i = 0; i < stream.size(); i++) {
        entry.format(sText21a, data[i], data[i]);
        line.append(entry);
        if ((i + 1) % 16 == 0) {
            if (trace.isEnabled(64))
                trace.debug(sString, line.c_str());
            line.truncate(0);
        }
    }
    if (i && i % 15) {
        if (trace.isEnabled(64))
            trace.debug(sString, line.c_str());
    }
}
