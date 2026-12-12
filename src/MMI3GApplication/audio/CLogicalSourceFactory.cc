/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceAudioManager __asm__("d_09cd9550");
extern const char msgNoEntry[] __asm__("s_094e1564");

int findSourceSink(const int &sink, const int &source, int &conn) __asm__("FUN_08381d78");

class CLogicalSourceFactory {
public:
    int getLogicalSource(int sink, int source) __asm__("FUN_083801d0");
};

int CLogicalSourceFactory::getLogicalSource(int sink, int source)
{
    CHBTrace trace(&traceAudioManager);
    if (sink == -3)
        return -2;
    int conn = -1;
    if (findSourceSink(sink, source, conn) == 1)
        return conn;
    trace.error(msgNoEntry);
    return -1;
}
