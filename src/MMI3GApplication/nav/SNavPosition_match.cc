/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
#include "SotMatchMessage.h"

struct SotDatabaseStatus {
    int m_0[61];
    short m_navCd;
    short m_246;
    int m_248[32];
};

void readStatus(SotDatabaseStatus *status) __asm__("FUN_08ebcaa8");
void readMatchedPosition(SNavPosition *position, const SotMatchMessage *match) __asm__("FUN_08f3e474");

void readMatchedPosition(SNavPosition *position, const SotMatchMessage *match)
{
    SotDatabaseStatus status;
    *(SNavPoint *)&position->m_longitude = match->m_point;
    position->m_flags = 0;
    if (match->m_count) {
        position->m_flags = 1;
    } else {
        readStatus(&status);
        if (status.m_navCd == -2)
            position->m_flags |= 2;
    }
    if (match->m_usage == 1)
        position->m_flags |= 8;
}
