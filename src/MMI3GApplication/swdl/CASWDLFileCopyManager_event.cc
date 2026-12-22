/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN7CHBListI9CHBStringE5clearEv=0x0806e1c4 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CASWDLFileCopyManager.h"
#include "CASWDLFileCopyEvent.h"

extern const char sSourceFile[] __asm__("s_095b09e4");
extern const char s0[] __asm__("s_095b1610");
extern const char sText[] __asm__("s_095b1310");

void CASWDLFileCopyManager::skipDevice(const CHBString &device, int isAll)
{
    stopThreads();
    if (!m_infos)
        hbAssertFailed(2104, sSourceFile);
    for (int i = 0; i < m_infos->count(); i++) {
        int isSkipped = (!isAll && ((*m_infos)[i].m_10 + CHBString(s0) == device || (*m_infos)[i].m_10 == device))
                        || (isAll && (*m_infos)[i].m_1ac == 0);
        if (isSkipped)
            (*m_infos)[i].m_140 = 1;
    }
    if (isAll || !start()) {
        CSwdlStateEvent *event = CSwdlStateEvent::create();
        event->m_state = 32;
        event->send();
        m_70 = 0;
    }
}

void CASWDLFileCopyManager::onEvent(CHBEvent *message)
{
    CASWDLFileCopyEventData &data = ((CASWDLFileCopyEvent *)message)->m_data;
    if (data.m_kind == CASWDLFileCopyEvent::ModuleFinished) {
        int failed = data.m_failed;
        const CASWDLFileCopyInfo &finished = data.m_info;
        if (!m_infos)
            hbAssertFailed(864, sSourceFile);
        for (int i = 0; i < m_infos->count(); i++) {
            CASWDLFileCopyInfo &info = (*m_infos)[i];
            if (info.m_device == finished.m_device && info.m_module == finished.m_module) {
                if (!failed)
                    postSpeechJob(info);
                info.m_18c = 1;
            }
        }
        if (!failed) {
            CSwdlStateEvent *event = CSwdlStateEvent::create();
            event->m_state = 47;
            event->setText(finished.m_device + CHBString(sText) + finished.m_module);
            event->send();
        }
    } else if (data.m_kind == CASWDLFileCopyEvent::Restarted) {
        remountTarget();
        CHBString device = data.device();
        if (!m_infos)
            hbAssertFailed(896, sSourceFile);
        for (int i = 0; i < m_infos->count(); i++) {
            CASWDLFileCopyInfo &info = (*m_infos)[i];
            if (info.m_10 == device || info.m_10 + CHBString(s0) == device) {
                info.m_18c = 0;
                m_copy->m_restart = 1;
                m_78 = 0;
                m_74 = 0;
                m_copy->stop(1);
                break;
            }
        }
    } else if (data.m_kind == CASWDLFileCopyEvent::Finished) {
        hbCancelThread(m_copyThread);
        m_copyThread = CSwdlNoThread;
        hbCancelThread(m_checkThread);
        m_checkThread = CSwdlNoThread;
        hbCancelThread(m_remountThread);
        m_remountThread = CSwdlNoThread;
        if (m_64 != 0 || m_68 == 0) {
            unsubscribe();
            if (m_64 != 0) {
                m_remountIndex = 0;
                m_remountMode = 1;
                m_remounted.clear();
                remountNext();
            } else {
                CSwdlStateEvent *event = CSwdlStateEvent::create();
                event->m_state = 32;
                event->send();
                m_70 = 0;
            }
        } else {
            startCopy(1);
        }
    } else {
        int isAll = data.m_kind == CASWDLFileCopyEvent::Skipped;
        if (isAll || data.m_kind == CASWDLFileCopyEvent::Aborted)
            skipDevice(data.device(), isAll);
    }
}
