/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/mme -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN6CHBJobC2Ev=0x08c78038 _ZTV6CHBJob=0x0980631c */
#include "CHBJob.h"

CHBJob::CHBJob()
{
    m_cancelled = 0;
    m_id.m_queue = 0;
    m_id.m_job = 0;
    m_12 = 0;
    m_16 = 0;
    m_stoppable = 1;
    m_28 = 0;
    m_32 = 0;
}
