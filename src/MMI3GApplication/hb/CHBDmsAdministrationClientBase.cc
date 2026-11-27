/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN30CHBDmsAdministrationClientBaseC2EPv=0x08f59b20 _ZN30CHBDmsAdministrationClientBaseD2Ev=0x08f59b8c _ZN30CHBDmsAdministrationClientBaseD1Ev=0x08f59c0c _ZN30CHBDmsAdministrationClientBaseD0Ev=0x08f59c8c _ZThn16_N30CHBDmsAdministrationClientBaseD1Ev=0x08f59c00 _ZThn16_N30CHBDmsAdministrationClientBaseD0Ev=0x08f59c80 _ZThn16_N30CHBDmsAdministrationClientBase7notify1Ev=0x08f59f6c _ZThn16_N30CHBDmsAdministrationClientBase7notify2Ev=0x08f59f88 _ZTV30CHBDmsAdministrationClientBase=0x0992fea4 _ZN18CHBClient_08f5acb8C2Ev=0x08f5acb8 _ZN18CHBClient_08f5acb8D2Ev=0x08f5acdc _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CHBDmsAdministrationClientBase.h"

extern const char sourceFile[] __asm__("s_0992ff44");

CHBDmsAdministrationClientBase::CHBDmsAdministrationClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CHBDmsAdministrationClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CHBDmsAdministrationClientBase::~CHBDmsAdministrationClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CHBDmsAdministrationClientBase::request(int id, bool start)
{
    if (m_broker == 0) {
        hbAssertFailed(73, sourceFile);
        return;
    }
    if (start)
        m_broker->request(id, this);
    else
        m_broker->cancel(id, this);
}

int CHBDmsAdministrationClientBase::vf3() { return hbNotSupported(); }
int CHBDmsAdministrationClientBase::vf4() { return hbNotSupported(); }
int CHBDmsAdministrationClientBase::vf5() { return hbNotSupported(); }
int CHBDmsAdministrationClientBase::vf6() { return hbNotSupported(); }
int CHBDmsAdministrationClientBase::vf7() { return hbNotSupported(); }
int CHBDmsAdministrationClientBase::vf8() { return hbNotSupported(); }
int CHBDmsAdministrationClientBase::vf9() { return hbNotSupported(); }
int CHBDmsAdministrationClientBase::vf10() { return hbNotSupported(); }
int CHBDmsAdministrationClientBase::vf11() { return hbNotSupported(); }
int CHBDmsAdministrationClientBase::vf12() { return hbNotSupported(); }
int CHBDmsAdministrationClientBase::vf13() { return hbNotSupported(); }
int CHBDmsAdministrationClientBase::vf14() { return hbNotSupported(); }
int CHBDmsAdministrationClientBase::vf15() { return hbNotSupported(); }
int CHBDmsAdministrationClientBase::vf16() { return hbNotSupported(); }
int CHBDmsAdministrationClientBase::vf17() { return hbNotSupported(); }
int CHBDmsAdministrationClientBase::vf18() { return hbNotSupported(); }
int CHBDmsAdministrationClientBase::vf19() { return hbNotSupported(); }
int CHBDmsAdministrationClientBase::vf20() { return hbNotSupported(); }
int CHBDmsAdministrationClientBase::vf21() { return hbNotSupported(); }
int CHBDmsAdministrationClientBase::vf22() { return hbNotSupported(); }
int CHBDmsAdministrationClientBase::vf23() { return hbNotSupported(); }
int CHBDmsAdministrationClientBase::vf24() { return hbNotSupported(); }
int CHBDmsAdministrationClientBase::vf25() { return hbNotSupported(); }
int CHBDmsAdministrationClientBase::vf26() { return hbNotSupported(); }
int CHBDmsAdministrationClientBase::vf27() { return hbNotSupported(); }
int CHBDmsAdministrationClientBase::vf28() { return hbNotSupported(); }
int CHBDmsAdministrationClientBase::vf29() { return hbNotSupported(); }
void CHBDmsAdministrationClientBase::notify1() {}
void CHBDmsAdministrationClientBase::notify2() {}
