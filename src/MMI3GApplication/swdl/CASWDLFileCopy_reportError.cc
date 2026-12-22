/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERK9CHBString=0x08609b1c _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN18CAGetFFSDataTargetC1Ev=0x086e6200 _ZN18CAGetFFSDataTargetD1Ev=0x086e6554 _ZN20CAWriteFFSDataTargetC1Ev=0x086e4808 _ZN20CAWriteFFSDataTargetD1Ev=0x086e5bfc _ZN26CASWDLFileCopyEventCreatorC1Ei=0x0864c374 _ZN26CASWDLFileCopyEventCreatorD1Ev=0x0864c33c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CASWDLFileCopy.h"
#include "CASWDLFileCopyEvent.h"
#include "CASWDownloadCtrlDataContainer.h"
#include "CHBTrace.h"
#include "CSwdlDataTarget.h"

int closeFile(int file) __asm__("FUN_086e8aac");

extern const char s0[] __asm__("s_095b1bf4");
extern const char sSourceFile[] __asm__("s_095b1a48");
extern const char sSWDLCheckPointTxtZ[] __asm__("s_095b1bf8");
extern const char sSWDLCheckPointTxtZ2[] __asm__("s_095b1c10");
extern const CHBTraceInfo copyTrace __asm__("d_09ce3660");

static inline int isEither(int error, int first, int second)
{
    return error == first || error == second;
}

void CASWDLFileCopy::reportError(int error)
{
    if (m_failed || m_isDone)
        return;
    if (m_targetFile != -1) {
        closeFile(m_targetFile);
        m_targetFile = -1;
    }
    if (m_sourceFile != -1) {
        closeFile(m_sourceFile);
        m_sourceFile = -1;
    }
    m_failed = 1;
    m_isDone = 1;
    const CASWDLFileCopyInfo *info = m_info;
    if (info) {
        CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
        container->setError(CSwdlString(info->m_device + CHBString(s0)), error,
                            CSwdlString(m_target), m_progress);
    } else {
        hbAssertFailed(1010, sSourceFile);
    }
    stop(1);
    CASWDLFileCopyEvent *event;
    int isReported = 0;
    if (isReported)
        CASWDLFileCopyEventCreator(CASWDLFileCopyEvent::Error).event()->send();
    event = CASWDLFileCopyEventCreator(CASWDLFileCopyEvent::ModuleFinished).event();
    event->m_data.setModuleFinished(*m_info, 1);
    event->send();
    event = CASWDLFileCopyEventCreator(CASWDLFileCopyEvent::Error).event();
    event->m_data.setError(error);
    event->m_data.setInfo(*m_info);
    event->send();
    if (isEither(error, 0x8d, 0x88) || isEither(error, 0x9b, 0x9c)) {
        CSwdlString name = m_checkpointPath + CSwdlString(sSWDLCheckPointTxtZ);
        CSwdlString oldName = m_checkpointPath + CSwdlString(sSWDLCheckPointTxtZ2);
        CAGetFFSDataTarget directory;
        CAWriteFFSDataTarget file;
        if (directory.exists(name, 0))
            file.remove(name);
        if (directory.exists(oldName, 0))
            file.remove(oldName);
    }
}

