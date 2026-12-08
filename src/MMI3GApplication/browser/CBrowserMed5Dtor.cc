/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN6HBBaseD2Ev=0x08f64fc4 _ZN9HBDerivedD1Ev=0x083ab4ac _ZN9HBDerivedD0Ev=0x083ab428 _ZdlPv=0x0807e414 _ZN7HBQueueD1Ev=0x0839ef38 _ZN9CHBStringD1Ev=0x08077774 _ZTV9HBDerived=0x094ec0e0 */
#pragma interface
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char fileDtor[] __asm__("s_094ec3d4");

struct HBBase {
    virtual ~HBBase();
    int m_4[3];
};

struct HBQueue {
    ~HBQueue();
    int m_[2];
};

struct HBHandle {
    int m_;
};

void shutdown(HBHandle *h, void *self) __asm__("FUN_08f64004");
void release(HBHandle *h) __asm__("FUN_08f63fbc");

struct HBDerived : public HBBase {
    ~HBDerived();
    CHBString m_16;
    int m_20[4];
    HBHandle *m_36;
    int m_40[4];
    CHBString m_56;
    int m_60[2];
    CHBString m_68;
    int m_72[2];
    HBQueue m_80;
};

HBDerived::~HBDerived()
{
    if (m_36 == 0)
        hbAssertFailed(58, fileDtor);
    else {
        shutdown(m_36, this);
        release(m_36);
    }
}
