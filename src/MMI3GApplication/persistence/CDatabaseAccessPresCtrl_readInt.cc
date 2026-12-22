/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CPersistencePresCtrl.h"

extern const CHBTraceInfo tiRequestReadInt __asm__("d_09d033c8");
extern const char sRequestReadInt[] __asm__("s_096bac14");
extern const char sReadValue[] __asm__("s_096bac54");
extern const char sReadFailed[] __asm__("s_096bac88");

void CDatabaseAccessPresCtrl::requestReadInt(const int &nameSpace, const long long &key)
{
    CHBTrace trace(&tiRequestReadInt);
    trace.info(sRequestReadInt, nameSpace, key);
    int value;
    if (readInt(nameSpace, key, value)) {
        trace.info(sReadValue, value);
        m_stub->responseReadInt(nameSpace, key, value, 0);
    } else if (!handleDefaultIntValue(nameSpace, key)) {
        trace.warning(sReadFailed, nameSpace, key);
        m_stub->responseReadInt(nameSpace, key, 0, 2);
    }
}
