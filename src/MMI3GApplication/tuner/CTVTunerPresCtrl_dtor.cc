/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/lmgr */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZdlPv=0x0807e414 _ZN16CTVEpgDataVectorD1Ev=0x08475114 _ZN16CTVTunerPresCtrlD1Ev=0x089b0138 _ZN16CTVTunerPresCtrlD0Ev=0x089afd90 _ZTV16CTVTunerPresCtrl=0x09713f78 _ZN13CTVTunerProxyD2Ev=0x091beebc _ZN16CTVTunerListenerD2Ev=0x08478f18 _ZN24CVideoManagementListenerD2Ev=0x0847e96c _ZN17CTVTunerSubSystemD2Ev=0x08fbaeb8 _ZN12CPersistenceD2Ev=0x08527160 _ZN18CPersistenceClientD2Ev=0x0871a394 _ZN13CPresCtrlBaseD2Ev=0x080753b4 */
#include "CTVTunerPresCtrl.h"

extern const CHBTraceInfo d_09d084e4 __asm__("d_09d084e4");
extern const char s_09714620[] __asm__("s_09714620");
extern const char s_09714630[] __asm__("s_09714630");
extern const char s_09714648[] __asm__("s_09714648");
extern const char s_0971465c[] __asm__("s_0971465c");
extern const char s_09714694[] __asm__("s_09714694");

CTVTunerPresCtrl::~CTVTunerPresCtrl()
{
    CHBTrace trace(&d_09d084e4);
    removeTVTunerListener(m_tvTuner, 0xc0000000, this);
    removeTVTunerListener(m_tvTuner, 0xc0000001, this);
    removeTVTunerListener(m_tvTuner, 0xc0000005, this);
    removeTVTunerListener(m_tvTuner, 0xc000000e, this);
    removeTVTunerListener(m_tvTuner, 0xc0000004, this);
    removeTVTunerListener(m_tvTuner, 0xc0000002, this);
    removeTVTunerListener(m_tvTuner, 0xc0000006, this);
    removeTVTunerListener(m_tvTuner, 0xc000000d, this);
    removeTVTunerListener(m_tvTuner, 0xc0000007, this);
    removeTVTunerListener(m_tvTuner, 0xc0000009, this);
    removeTVTunerListener(m_tvTuner, 0xc000000a, this);
    removeTVTunerListener(m_tvTuner, 0xc000000b, this);
    removeTVTunerListener(m_tvTuner, 0xc000000c, this);
    removeTVTunerListener(m_tvTuner, 0xc000000f, this);
    removeTVTunerListener(m_tvTuner, 0xc0000010, this);
    removeTVTunerListener(m_tvTuner, 0xc0000011, this);
    removeTVTunerListener(m_tvTuner, 0xc0000012, this);
    removeTVTunerListener(m_tvTuner, 0xc0000014, this);
    removeTVTunerListener(m_tvTuner, 0x80000004, this);
    removeTVTunerListener(m_tvTuner, 0x80000001, this);
    removeTVTunerListener(m_tvTuner, 0x80000007, this);
    removeTVTunerListener(m_tvTuner, 0x80000010, this);
    removeTVTunerListener(m_tvTuner, 0xc0000016, this);
    removeTVTunerListener(m_tvTuner, 0x80000003, this);
    removeTVTunerListener(m_tvTuner, 0x80000011, this);
    removeTVTunerListener(m_tvTuner, 0xc0000003, this);
    removeTVTunerListener(m_tvTuner, 0xc0000017, this);
    releaseTVTuner(s_09714620);
    removeVideoListener(m_video, 0xc0000000, this);
    if (m_videoRunning)
        stopVideo();
    releaseVideoManagement(s_09714630);
    {
        CHBString name(*getProgramName());
        removeClient(m_registry, name);
    }
    releaseClientRegistry(m_registry);
    removePersistenceClient(m_persistence, 0x80000003, this);
    removePersistenceClient(m_persistence, 0x80000002, this);
    releasePersistence(s_09714648);
    trace.info(s_0971465c, lmgrUnregisterDisplayable(TVTUNER_DISPLAYABLE));
    trace.info(s_09714694, lmgrComponentDisconnect());
}
