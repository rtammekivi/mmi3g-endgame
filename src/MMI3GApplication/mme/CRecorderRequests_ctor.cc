/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CRecorderRequestsC1Ev=0x087a4ad4 _ZTV17CRecorderRequests=0x0960390c */
#include "CPMMEMediaRecorderPresCtrl.h"

CRecorderRequests::CRecorderRequests()
    : m_folder(0), m_flags(0), m_deleteFlags(0), m_aborted(0), m_suspended(1), m_userAbort(0), m_syncing(0),
      m_stopped(0), m_spaceRequested(0), m_capacityRequested(0)
{
}
