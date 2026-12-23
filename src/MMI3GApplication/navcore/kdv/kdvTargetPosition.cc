/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
#include "kdvTargets.h"
#include "kdvTrace.h"

extern STraceChannel traceKdvState __asm__("d_09a5bfb4");
extern const char s_severalPositions[] __asm__("s_098a0610");

void setTargetPosition(SKdvTarget *target, const SKdvPoint *position) __asm__("FUN_08ed3834");

void setTargetPosition(SKdvTarget *target, const SKdvPoint *position)
{
    if (target->m_position.m_x || target->m_position.m_y)
        kdvTrace(&traceKdvState, s_severalPositions);
    target->m_position = *position;
}
