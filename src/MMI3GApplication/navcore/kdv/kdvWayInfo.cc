/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-builtin-memset -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop -fno-regmove */
/* asmtree-syms: memset=0x0804b7cc */
#include "CKdvMetaArray.h"

extern "C" void *memset(void *to, int value, unsigned size);

void clearWayInfo(SKdvWayInfo *info)
{
    memset(info, 0, sizeof(*info));
    info->m_first.m_heading = -1;
    info->m_last.m_heading = -1;
}
