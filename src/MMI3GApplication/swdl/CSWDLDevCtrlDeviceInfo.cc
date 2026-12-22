/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN16CSWDLDevCtrlBaseD2Ev=0x080753b4 _ZN22CSPHSwdlDeviceInfoStubD2Ev=0x086325e4 _ZN23CSwdlVersionEventClientD2Ev=0x0860cb80 _ZN22CSWDLDevCtrlDeviceInfoD1Ev=0x086234f0 _ZN22CSWDLDevCtrlDeviceInfoD0Ev=0x08623450 _ZThn20_N22CSWDLDevCtrlDeviceInfoD1Ev=0x086234e4 _ZThn20_N22CSWDLDevCtrlDeviceInfoD0Ev=0x08623444 _ZThn140_N22CSWDLDevCtrlDeviceInfoD1Ev=0x086234d4 _ZThn140_N22CSWDLDevCtrlDeviceInfoD0Ev=0x08623434 _ZTV22CSWDLDevCtrlDeviceInfo=0x095a85dc _ZN20CSwdlDeviceInfoStateC1EP22CSWDLDevCtrlDeviceInfo=0x0864fc04 _ZN21CSwdlDeviceInfoState2C1EP22CSWDLDevCtrlDeviceInfo=0x0865191c _ZN21CSwdlDeviceInfoState3C1EP22CSWDLDevCtrlDeviceInfo=0x08653fe8 _ZN21CSwdlDeviceInfoState4C1EP22CSWDLDevCtrlDeviceInfo=0x0865474c _ZN17CSwdlHmiEventDataC1EiPK15CSwdlStringListiRK9CHBStringS5_ii=0x0863a360 _ZN17CSwdlHmiEventDataD1Ev=0x0863a324 _ZN22CSWDLDevCtrlDeviceInfo14requestSetModeERKi=0x086235d8 _ZThn20_N22CSWDLDevCtrlDeviceInfo14requestSetModeERKi=0x086235cc _ZN22CSWDLDevCtrlDeviceInfo14onVersionEventERK17CSwdlVersionEvent=0x086233c0 _ZThn140_N22CSWDLDevCtrlDeviceInfo14onVersionEventERK17CSwdlVersionEvent=0x086233b0 */
#include "CSWDLDevCtrlDeviceInfo.h"

extern const char sCSWDLDevCtrlDeviceInfoCpp[] __asm__("s_095a86dc");
extern const char sText0[] __asm__("s_095a86f8");

void *operator new(unsigned) throw();

CSWDLDevCtrlDeviceInfo::~CSWDLDevCtrlDeviceInfo()
{
    unsubscribeVersionEvents();
    if (m_state) {
        delete m_state;
        m_state = 0;
    }
}

void CSWDLDevCtrlDeviceInfo::requestSetMode(const int &mode)
{
    setMode(mode);
    if (m_state) {
        delete m_state;
        m_state = 0;
    }
    if (mode == 1)
        m_state = new CSwdlDeviceInfoState(this);
    else if (mode == 2)
        m_state = new CSwdlDeviceInfoState2(this);
    else if (mode == 3)
        m_state = new CSwdlDeviceInfoState3(this);
    else if (mode == 4)
        m_state = new CSwdlDeviceInfoState4(this);
    else
        hbAssert(95, sCSWDLDevCtrlDeviceInfoCpp);
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    if (container->downloadMode() == 4) {
        container->setDeviceInfoState(1);
        createHmiEvent(CSwdlHmiEventData(8, 0, 0, sText0, sText0, 0, 0))->send();
    }
}

void CSWDLDevCtrlDeviceInfo::onVersionEvent(const CSwdlVersionEvent &event)
{
    const CSwdlDownloadState &state = event.m_event;
    if (state.state() == 23) {
        CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
        if (m_mode == 2 && container->isDeviceInfoRequested())
            setDownloadProgress(eventText(state));
    }
}
