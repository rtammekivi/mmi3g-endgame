/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo trace087b997c __asm__("d_09cf9e5c");
extern const char s0_087b997c[] __asm__("s_096108b8");
extern const char s1_087b997c[] __asm__("s_096108bc");
CHBString left087b997c(const CHBString *s, const CHBStringIterator &it) __asm__("FUN_080792ec");

typedef void (*Fn)(void *, const CHBString *, const CHBString *);

class Cls087b997c {
public:
    void f087b997c(const CHBString *str) __asm__("FUN_087b997c");
};

void Cls087b997c::f087b997c(const CHBString *str)
{
    CHBTrace trace(&trace087b997c);
    CHBStringIterator it = str->findLast(CHBString(s0_087b997c));
    it.advance(it, 1);
    CHBString right = str->mid(it);
    CHBString left = left087b997c(str, it);
    if (trace.isEnabled(64))
        trace.debug(s1_087b997c, left.c_str(), right.c_str());
    int vt = *(int *)this;
    (*(Fn *)(vt + 116))(this, &left, &right);
}
