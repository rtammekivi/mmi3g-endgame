/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceAudioManagerStub __asm__("d_09cd9680");
extern const char msgRegisterSource[] __asm__("s_094e6cb4");
extern const char msgRegisterSink[] __asm__("s_094e6ce0");

const char *sourceName(int id) __asm__("FUN_083816d8");
const char *sinkName(int id) __asm__("FUN_08381cb0");

class CAudioManagerStub {
public:
    void registerSource(int src, unsigned char a, unsigned char b, unsigned char c) __asm__("FUN_0838ce04");
    void registerSink(int sink, unsigned char a, unsigned char b, unsigned char c) __asm__("FUN_0838ce74");
};

void CAudioManagerStub::registerSource(int src, unsigned char a, unsigned char b, unsigned char c)
{
    CHBTrace t(&traceAudioManagerStub);
    t.error(msgRegisterSource, sourceName(src), a, b, c);
}

void CAudioManagerStub::registerSink(int sink, unsigned char a, unsigned char b, unsigned char c)
{
    CHBTrace t(&traceAudioManagerStub);
    t.error(msgRegisterSink, sinkName(sink), a, b, c);
}
