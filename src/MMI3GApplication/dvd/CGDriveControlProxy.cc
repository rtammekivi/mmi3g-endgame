/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGInternalDriveControl.h"

extern const char s_fatalError[] __asm__("s_094f6b60");
extern const char s_loaderInfo[] __asm__("s_094f6b78");
extern const char s_mechanicalStatus[] __asm__("s_094f6ba0");
extern const char s_discStatus[] __asm__("s_094f6bb8");
extern const char s_doorStatus[] __asm__("s_094f6bcc");
extern const char s_slotPosition[] __asm__("s_094f6be0");
extern const char s_slotCount[] __asm__("s_094f6bf8");
extern const char s_slotState[] __asm__("s_094f6c0c");

extern const CHBTraceInfo traceProxy __asm__("d_09cd9ed8");
extern const CHBTraceInfo traceProxyLoader __asm__("d_09cd9ef0");

void CGDriveControlProxy::responseFatalError(const int &error)
{
    CHBTrace trace(&traceProxy);
    trace.info(s_fatalError, errorCodeName(error));
    if (error == 8) {
        m_drive->m_interface.notifyError(1, 9);
        m_drive->m_interface.updateDriveEnabled(0);
    } else if (error == 10) {
        m_drive->reopen();
    } else if (error == 9) {
        m_drive->m_interface.notifyError(1, 3);
    }
}

void CGDriveControlProxy::responseLoaderInfo(const int &mechanicalStatus, const int &discStatus, const int &doorStatus,
                                             const CDriveLoaderInfo &info)
{
    CHBTrace trace(&traceProxyLoader);
    if (trace.isEnabled(8)) {
        trace.info(s_loaderInfo);
        trace.info(s_mechanicalStatus, mechanicalStatusName(mechanicalStatus));
        trace.info(s_discStatus, discStatusName(discStatus));
        trace.info(s_doorStatus, doorStatusName(doorStatus));
        trace.info(s_slotPosition, info.slot());
        trace.info(s_slotCount, info.slots().count());
        for (int i = 0; i < info.slots().count(); i++)
            trace.info(s_slotState, i, slotStateName(info.slots()[i]));
    }
    m_drive->dispatchLoaderInfo(mechanicalStatus, discStatus, doorStatus, info);
}
