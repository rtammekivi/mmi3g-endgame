/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN20CASWDLFileCopyThreadC1EP14CASWDLFileCopyRK24CASWDLFileCopyInfoVectorPiS5_=0x0863d618 _ZN20CASWDLFileCopyThreadD1Ev=0x0863c988 */
#include "CASWDLFileCopyThread.h"

class CHBThread {
public:
    void run(CHBWorkerThread *worker) __asm__("FUN_08083618");
};

struct CASWDLFileCopyThreadArguments {
    CASWDLFileCopy **m_copy;
    const CASWDLFileCopyInfoVector *m_infos;
    int **m_stopped;
    int **m_failed;
};

void runFileCopyThread(CASWDLFileCopyThreadArguments *arguments, CHBThread *thread) __asm__("FUN_08644b80");
void runFileCopyThread(CASWDLFileCopyThreadArguments *arguments, CHBThread *thread)
{
    CASWDLFileCopyThread worker(*arguments->m_copy, *arguments->m_infos, *arguments->m_stopped, *arguments->m_failed);
    thread->run(&worker);
}
