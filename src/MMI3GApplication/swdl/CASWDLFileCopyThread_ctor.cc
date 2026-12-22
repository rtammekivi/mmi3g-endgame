/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN15CHBWorkerThreadC2Ev=0x08c781e8 _ZN18CAGetFFSDataTargetC1Ev=0x086e6200 _ZN18CSwdlSortedStringsC1Ei=0x0860f324 _ZN20CASWDLFileCopyThreadC1EP14CASWDLFileCopyRK24CASWDLFileCopyInfoVectorPiS5_=0x0863d618 _ZN24CASWDLFileCopyInfoVectorC1ERKS_=0x0863d5f4 _ZN7CHBListI9CHBStringEC1Ev=0x080642b0 _ZTV20CASWDLFileCopyThread=0x095afd0c */
#include "CASWDLFileCopyThread.h"

extern const char sSourceFile[] __asm__("s_095afd3c");

CASWDLFileCopyThread::CASWDLFileCopyThread(CASWDLFileCopy *copy, const CASWDLFileCopyInfoVector &infos, int *stopped, int *failed)
    : m_infos(infos), m_todoDirectories(100), m_todoFiles(2500), m_index(-1), m_isSingleFile(0), m_stopped(stopped), m_failed(failed),
      m_resumed(0), m_copy(copy), m_started(0), m_copying(0), m_checking(0)
{
    if (!m_copy)
        hbAssertFailed(99, sSourceFile);
    if (!m_stopped)
        hbAssertFailed(101, sSourceFile);
    m_metaInfoCrc = CASWDownloadCtrlDataContainer::instance()->metaInfoCrc();
}
