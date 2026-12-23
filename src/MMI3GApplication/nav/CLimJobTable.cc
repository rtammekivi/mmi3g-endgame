/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN12CLimJobTableC1Ev=0x08f04fbc _ZN12CLimJobTableD1Ev=0x08f05014 _ZN7SLimJobC1Ev=0x08f04fa4 _ZN10CLimFilterD1Ev=0x08efe234 */
#include "CLim.h"

CLimJobTable::CLimJobTable()
{
    m_first = 0;
    m_last = 0;
    for (unsigned short i = 0; i < JobAmount; i++)
        m_jobs[i].m_id = i + 1;
}

CLimJobTable::~CLimJobTable()
{
}
