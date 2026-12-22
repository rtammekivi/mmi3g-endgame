/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN21CtemicscpEventHandlerC2EPKc=0x08182f60 _ZN21CtemicscpEventHandlerD2Ev=0x08182f1c _ZTV19Ctemicdevicescpctrl=0x09727cd8 _ZN19CtemicdevicescpctrlD0Ev=0x089ed8e0 _ZN19CtemicdevicescpctrlD1Ev=0x089ed92c _ZN19CtemicdevicescpctrlD2Ev=0x089ed970 _ZN9CHBObjectC2Ev=0x08075388 _ZN9CHBObjectD2Ev=0x080753b4 */
#include "Ctemicdevicescpctrl.h"

extern const char apiMissing[] __asm__("s_09727d14");

void Ctemicdevicescpctrl::processEvent(CtemicscpEvent *event)
{
    CHBTrace trace(&deviceControlTrace);
    if (m_api) {
        const int &type = reinterpret_cast<CtemicscpApiEvent *>(event)->m_type;
        switch (type) {
        case 12:
            onConnected(m_api, type);
            setConnected(1);
            break;
        case 13:
            onDisconnected(m_api, type);
            setConnected(0);
            break;
        case 14:
            onReset(m_api, type);
            break;
        default:
            onCommand(m_api, type);
            break;
        }
    } else {
        trace.error(apiMissing);
    }
}

Ctemicdevicescpctrl::~Ctemicdevicescpctrl()
{
    if (m_api)
        m_api->removeListener(this);
}
