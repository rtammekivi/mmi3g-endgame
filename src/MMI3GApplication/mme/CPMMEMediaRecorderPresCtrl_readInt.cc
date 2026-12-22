/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTraceMacros.h"
#include "CPMMEMediaRecorderPresCtrl.h"

extern const CHBTraceInfo traceReadInt __asm__("d_09cf7d80");
extern const char sNameSpace[] __asm__("s_095e8864");
extern const char sKey[] __asm__("s_095e88a4");
extern const char sReadFailed[] __asm__("s_095e88dc");

enum { NAMESPACE_IOC = 3 };
enum { KEY_CODING = 0x11000d };
enum { CODING_MASK = 3 };

void CPMMEMediaRecorderPresCtrl::responseReadInt(int nameSpace, long long key, int value, const int &error)
{
    CHBTrace trace(&traceReadInt);
    if (nameSpace != NAMESPACE_IOC) {
        trace.info(sNameSpace, NAMESPACE_IOC, nameSpace);
        return;
    }
    if (key != KEY_CODING) {
        TRACE_INFO(trace, sKey, key, value, (unsigned char)error);
        return;
    }
    if (error) {
        trace.info(sReadFailed, (unsigned char)error);
        return;
    }
    setCoding(value & CODING_MASK);
}
