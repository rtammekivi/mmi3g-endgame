/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CHBString.h"

struct Sink22J {
    void put(const CHBString &s) __asm__("FUN_0898e000");
};

extern const CHBTraceInfo trace0898ff98 __asm__("d_09d06d2c");
extern const char msgA0898ff98[] __asm__("s_09700f80");
extern const char msgB0898ff98[] __asm__("s_09700ad4");

class CSms22J {
public:
    void f0898ff98(int a) __asm__("FUN_0898ff98");

private:
    char m_0[44];
    Sink22J *m_2c;
};

void CSms22J::f0898ff98(int a)
{
    CHBTrace trace(&trace0898ff98);
    trace.info(msgA0898ff98, a);
    Sink22J *sink = m_2c;
    CHBString s(msgB0898ff98);
    sink->put(s);
}
