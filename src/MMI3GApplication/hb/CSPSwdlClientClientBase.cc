/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN23CSPSwdlClientClientBaseC2EPv=0x086bf4d8 _ZN23CSPSwdlClientClientBaseD2Ev=0x086bf544 _ZN23CSPSwdlClientClientBaseD1Ev=0x086bf5c4 _ZN23CSPSwdlClientClientBaseD0Ev=0x086bf644 _ZThn16_N23CSPSwdlClientClientBaseD1Ev=0x086bf5b8 _ZThn16_N23CSPSwdlClientClientBaseD0Ev=0x086bf638 _ZThn16_N23CSPSwdlClientClientBase7notify1Ev=0x086bf6e8 _ZThn16_N23CSPSwdlClientClientBase7notify2Ev=0x086bf704 _ZTV23CSPSwdlClientClientBase=0x095c68e8 _ZN18CHBClient_086c0040C2Ev=0x086c0040 _ZN18CHBClient_086c0040D2Ev=0x086c0064 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSPSwdlClientClientBase.h"

extern const char sourceFile[] __asm__("s_095c6924");

CSPSwdlClientClientBase::CSPSwdlClientClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSPSwdlClientClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSPSwdlClientClientBase::~CSPSwdlClientClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

int CSPSwdlClientClientBase::vf3() { return hbNotSupported(); }
int CSPSwdlClientClientBase::vf4() { return hbNotSupported(); }
void CSPSwdlClientClientBase::notify1() {}
void CSPSwdlClientClientBase::notify2() {}
