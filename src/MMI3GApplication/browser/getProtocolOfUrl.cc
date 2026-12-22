/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo traceGetProtocolOfUrl __asm__("d_09cfc914");
extern const char formatProtocol[] __asm__("s_09657b24");
extern const char msgProtocol[] __asm__("s_09657b2c");
extern const char msgFound[] __asm__("s_09657b44");
extern const char msgNotFound[] __asm__("s_09657b68");
extern const char *sProtocols[] __asm__("d_09a3ba94");

const char *getProtocolOfUrl(void *, const CHBString &url) __asm__("FUN_08820fd0");

const char *getProtocolOfUrl(void *, const CHBString &url)
{
    CHBTrace trace(&traceGetProtocolOfUrl);
    for (int p = 0; sProtocols[p]; p++) {
        CHBString prefix;
        prefix.format(formatProtocol, sProtocols[p]);
        if (trace.isEnabled(64))
            trace.debug(msgProtocol, prefix.c_str());
        if (url.find(prefix) == url.begin()) {
            if (trace.isEnabled(64))
                trace.debug(msgFound, url.c_str(), sProtocols[p]);
            return sProtocols[p];
        }
    }
    if (trace.isEnabled(64))
        trace.debug(msgNotFound, url.c_str());
    return 0;
}
