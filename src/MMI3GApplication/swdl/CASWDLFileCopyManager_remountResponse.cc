/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN11CSwdlStringC1ERK9CHBString=0x08609b1c _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN17CSwdlStringVectorC1Eii=0x0860f394 _ZN26CASWDLFileCopyEventCreatorC1Ei=0x0864c374 _ZN26CASWDLFileCopyEventCreatorD1Ev=0x0864c33c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZThn16_N21CASWDLFileCopyManager7onTimerEi=0x086475e8 _ZThn60_N21CASWDLFileCopyManager24responseRemountPartitionERKiiS1_=0x086476d0 */
#include "CASWDLFileCopyManager.h"
#include "CASWDLFileCopyEvent.h"

extern const CHBTraceInfo traceFileCopyManager __asm__("d_09ce3638");
extern const CHBString copyThreadName __asm__("d_09ce3634");
extern const CHBString checkThreadName __asm__("d_09ce3630");
extern const CHBString remountThreadName __asm__("d_09ce362c");

unsigned short startCopyThread(CASWDLFileCopy *&copy, const CASWDLFileCopyInfoVector &infos, int *const &stopping, int *const &failed,
                    const char *name) __asm__("FUN_086434c4");
unsigned short startCheckThread(CASWDLFileCopy *&copy, const char *name) __asm__("FUN_08643518");
unsigned short startRemountThread(CASWDLFileCopy *&copy, const char *name) __asm__("FUN_08643540");

extern const char sSourceFile[] __asm__("s_095b09e4");
extern const char sResponseRemountPartition[] __asm__("s_095b15cc");

CSwdlStringVector CASWDLFileCopyManager::deviceNames()
{
    if (!m_infos)
        hbAssertFailed(2419, sSourceFile);
    CSwdlStringVector names(1, 1);
    for (int i = 0; i < m_infos->count(); i++) {
        const CASWDLFileCopyInfo &info = (*m_infos)[i];
        if (names.indexOf(CSwdlString(info.m_device)) == -1)
            names.append(CSwdlString(info.m_device));
    }
    return names;
}

void CASWDLFileCopyManager::onTimer(int timer)
{
    if (m_timer.isExpired(timer)) {
        if (m_remountIndex - 1 < 0)
            hbAssertFailed(988, sSourceFile);
        if (m_remountIndex - 1 >= m_copyInfos.count())
            hbAssertFailed(989, sSourceFile);
        m_2c8 = 0;
        CASWDLFileCopyEvent *event = CASWDLFileCopyEventCreator(CASWDLFileCopyEvent::Error).event();
        event->m_data.setError(151);
        event->m_data.setInfo(m_copyInfos[m_remountIndex - 1]);
        event->send();
    }
}

void CASWDLFileCopyManager::responseRemountPartition(const int &partition, int mode, const int &failed)
{
    CHBTrace trace(&traceFileCopyManager);
    trace.info(sResponseRemountPartition, partition, mode, failed, m_remountMode);
    if (m_remountMode == 0 && failed) {
        CASWDLFileCopyEvent *event = CASWDLFileCopyEventCreator(CASWDLFileCopyEvent::Error).event();
        if (m_remountIndex - 1 < 0)
            hbAssertFailed(411, sSourceFile);
        if (m_remountIndex - 1 >= m_copyInfos.count())
            hbAssertFailed(412, sSourceFile);
        event->m_data.setError(150);
        event->m_data.setInfo(m_copyInfos[m_remountIndex - 1]);
        event->send();
        return;
    }
    if (!remountNext()) {
        if (m_remountMode != 0) {
            CSwdlStateEvent *event = CSwdlStateEvent::create();
            event->m_state = 32;
            event->send();
            m_70 = 0;
        } else {
            m_78 = 0;
            m_74 = 0;
            m_copy->m_finished = 0;
            m_copy->m_restart = 0;
            if ((m_copyThread = startCopyThread(m_copy, m_copyInfos, &m_stopping, &m_74, copyThreadName.c_str())) == CSwdlNoThread)
                hbAssertFailed(451, sSourceFile);
            if ((m_checkThread = startCheckThread(m_copy, checkThreadName.c_str())) == CSwdlNoThread)
                hbAssertFailed(455, sSourceFile);
            if ((m_remountThread = startRemountThread(m_copy, remountThreadName.c_str())) == CSwdlNoThread)
                hbAssertFailed(459, sSourceFile);
        }
    }
}
