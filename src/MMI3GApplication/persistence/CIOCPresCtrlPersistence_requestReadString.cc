/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CIOCPresCtrlDevices.h"

extern const CHBTraceInfo traceRequestReadString __asm__("d_09d03bbc");
extern const char textReadString[] __asm__("s_096c62e4");
extern const char textWrongKey[] __asm__("s_096c631c");
extern const char textInvalidKey[] __asm__("s_096c6250");

static inline int isPersistenceKey(const long long &key)
{
    return (key >= 0x110000 && key <= 0x110013) || (key >= 0x120000 && key <= 0x12ffff);
}

void CIOCPresCtrlPersistence::requestReadString(const long long &key)
{
    CHBTrace trace(&traceRequestReadString);
    trace.info(textReadString, key);
    if (isPersistenceKey(key)) {
        processReadString(key, 0);
    } else {
        trace.warning(textWrongKey, key);
        CHBString text(textInvalidKey);
        m_stub->responseReadString(3, key, text, 2);
    }
}
