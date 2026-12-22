/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN16CHBComponentBaseD2Ev=0x080753b4 _ZN25CSPHTunerAnnouncementStubD2Ev=0x091bd340 _ZN18CAMFMTunerListenerD2Ev=0x0912c7fc _ZN29CAMFMTunerEngineeringListenerD2Ev=0x09130018 _ZN17CDABTunerListenerD2Ev=0x0916b294 _ZN28CDABTunerEngineeringListenerD2Ev=0x0916f894 _ZN16CHBTimerListenerD2Ev=0x080857fc _ZN26CTunerAnnouncementPresCtrlD1Ev=0x089ae6f8 _ZN26CTunerAnnouncementPresCtrlD0Ev=0x089ae510 _ZTV26CTunerAnnouncementPresCtrl=0x09712a9c _ZdlPv=0x0807e414 */

#include "CTunerAnnouncementPresCtrl.h"

extern const char *dabRoleName __asm__("d_09a50484");
extern const char *fmRoleName __asm__("d_09a50488");

CTunerAnnouncementPresCtrl::~CTunerAnnouncementPresCtrl()
{
    if (m_fm) {
        m_fm->removeListener(this);
        CAMFMTunerProxy::releaseProxy(fmRoleName);
    }
    if (m_fmEngineering) {
        m_fmEngineering->removeListener(this);
        CAMFMTunerEngineeringProxy::releaseProxy(fmRoleName);
    }
    if (m_dab) {
        m_dab->removeListener(this);
        CDABTunerProxy::releaseProxy(dabRoleName);
    }
    if (m_dabEngineering) {
        m_dabEngineering->removeListener(this);
        CDABTunerEngineeringProxy::releaseProxy(dabRoleName);
    }
}
