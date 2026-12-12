#include <stdlib.h>
#include "flexgps.h"

extern int FlexGPS_FwBufReleaseCnt __asm__("d_0808e61c");
extern void *FlexGPS_FwBuf __asm__("d_08092c74");

void FlexGPS_ReleaseFwBuffer(void)
{
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "Release GPS FW Buffer from memory (ptr:0x%X) %d times\n", FlexGPS_FwBuf,
              FlexGPS_FwBufReleaseCnt);
    FlexGPS_FwBufReleaseCnt++;
    if (FlexGPS_FwBuf == NULL) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 1, "Release GPS FW Buffer from memory , mag keinen Null Pointer l\366schen\n");
        return;
    }
    free(FlexGPS_FwBuf);
    FlexGPS_FwBuf = NULL;
}
