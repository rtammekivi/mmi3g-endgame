/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1ERK9CHBString=0x08609b1c _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN26CASWDLFileCopyEventCreatorC1Ei=0x0864c374 _ZN26CASWDLFileCopyEventCreatorD1Ev=0x0864c33c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CASWDLFileCopyThread.h"
#include "CASWDLFileCopyEvent.h"

extern const char sFirstUnit[] __asm__("s_095b0268");

void CASWDLFileCopyThread::reportError(int error, const CASWDLFileCopyInfo &info, const CSwdlString &detail)
{
    if (!*m_failed) {
        *m_failed = 1;
        CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
        container->setError(CSwdlString(info.m_device + CHBString(sFirstUnit)), error,
                            detail, 0);
        m_copy->stop(1);
        CASWDLFileCopyEvent *event;
        int isReported = 0;
        if (isReported)
            CASWDLFileCopyEventCreator(CASWDLFileCopyEvent::Error).event()->send();
        event = CASWDLFileCopyEventCreator(CASWDLFileCopyEvent::ModuleFinished).event();
        event->m_data.setModuleFinished(info, 1);
        event->send();
        event = CASWDLFileCopyEventCreator(CASWDLFileCopyEvent::Error).event();
        event->m_data.setError(error);
        event->m_data.setInfo(info);
        event->send();
    }
}

