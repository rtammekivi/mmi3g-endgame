/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
#include "CTmcTrackLocationTables.h"

struct SDatabaseStatus {
    int m_0[61];
    short m_area;
    short m_246;
    int m_248[32];
};

int getChunkOfPosition(STmcPosition position, int *error) __asm__("FUN_08eac680");
void readStatus(SDatabaseStatus *status) __asm__("FUN_08ebcaa8");
int tmcNearestArea(const STmcPosition *position) __asm__("FUN_08264bb4");

int tmcNearestArea(const STmcPosition *position)
{
    SDatabaseStatus status;
    if (position && (position->m_x || position->m_y)) {
        int error;
        int area = getChunkOfPosition(*position, &error);
        if (!error)
            return area;
    }
    readStatus(&status);
    return status.m_area;
}
