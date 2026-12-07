/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo i088179d4 __asm__("d_09cfc2cc");
extern const char mA[] __asm__("s_096545e4");
extern const char mB[] __asm__("s_09654628");
extern const char mC[] __asm__("s_09654648");
extern const char mS[] __asm__("s_096527bc");
void call0881da24(void *p) __asm__("FUN_0881da24");

class B088179d4 {
public:
    CHBString name(int id) __asm__("FUN_08817620");
};

typedef void (*Vf)(char *, const int &);

struct Msg088179d4 {
    int pad;
    int id;
};

void f088179d4(char *self, const Msg088179d4 *a) __asm__("FUN_088179d4");
void f088179d4(char *self, const Msg088179d4 *a)
{
    CHBTrace trace(&i088179d4);
    CHBString s = ((B088179d4 *)self)->name(a->id);
    if (trace.isEnabled(64))
        trace.debug(mA, self, a->id, s.c_str());
    if ((unsigned)(a->id - 1) <= 1) {
        trace.info(mB);
        char *vt = *(char **)self;
        int z = 0;
        (*(Vf *)(vt + 124 + 8))(self, z);
        CHBString *cur = (CHBString *)(self + 0x348);
        bool diff;
        {
            CHBString s2(mS);
            diff = *cur != s2;
        }
        if (diff) {
            if (trace.isEnabled(64))
                trace.debug(mC, cur->c_str());
            *(CHBString *)(self + 0x444) = *cur;
            call0881da24(self + 0x1c8);
        }
        return;
    }
}
