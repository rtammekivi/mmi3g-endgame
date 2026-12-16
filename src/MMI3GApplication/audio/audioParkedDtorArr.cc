/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN3M9cD1Ev=0x0804d504 _ZN4BaseD2Ev=0x089ec67c _ZdlPv=0x0807e414 _ZN1CD1Ev=0x08604710 _ZN1CD0Ev=0x08604658 _ZTV1C=0x0959feb4 */
#pragma interface
#include "CHBTrace.h"
extern const CHBTraceInfo ti __asm__("d_09ce2f44");
void xfree(void *) __asm__("FUN_0807e3c4");
struct CHBString { int p; ~CHBString(); };
struct M9c { int p; ~M9c(); };
struct Base {
    char pad[0x88];
    virtual ~Base();
};
struct C : Base {
    CHBString m_8c;
    CHBString m_90;
    char **m_arr;
    int m_98;
    M9c m_9c;
    virtual ~C();
};
C::~C() {
    CHBTrace trace(&ti);
    int i = 0;
    if (m_arr) {
        while (m_arr[i]) {
            xfree(m_arr[i]);
            i++;
        }
        xfree(m_arr);
    }
}
