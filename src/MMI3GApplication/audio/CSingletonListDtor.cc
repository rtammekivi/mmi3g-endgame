/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CM836d8D1Ev=0x0836d80c _ZdlPv=0x0807e414 _ZTV8C836d82c=0x09497148 _ZN8C836d82cD0Ev=0x0836d82c _ZN8C836d82cD1Ev=0x0836d8c8 */
#pragma interface
#include "CHBTrace.h"

class CItem836d8 {
public:
    virtual ~CItem836d8();
};

struct Node836d8 {
    CItem836d8 *obj;
    Node836d8 *next;
};

extern Node836d8 *gHead836d8 __asm__("d_09a33534");
extern const char msgDtor836d8[] __asm__("s_0949717c");

class CM836d8 {
public:
    ~CM836d8();
    int m_0;
};

class C836d82c {
public:
    virtual ~C836d82c();
    CM836d8 m_4;
};

C836d82c::~C836d82c()
{
    CHBTrace trace((const CHBTraceInfo *)0x09cd9198);
    trace.info(msgDtor836d8);
    while (gHead836d8) {
        Node836d8 *next = gHead836d8->next;
        delete gHead836d8->obj;
        delete gHead836d8;
        gHead836d8 = next;
    }
    gHead836d8 = 0;
}
