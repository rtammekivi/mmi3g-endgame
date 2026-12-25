/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

void STTS_FireText(char *text, void *callback)
{
    struct SttsEvent event;
    int size = 0;
    int len;

    event.io = 0;
    event.copy = 0;
    if (callback != 0) {
        if (text != 0) {
            len = StarRec_PAL_strlen(text) + 1;
            size = len;
            if (StarRec_IoMemInit(&event.io, text, size, size, 0, 2) == 0) {
                event.copy = event.io;
                STTS_FireCallback(callback, &event, 6);
                StarRec_IoMemClose(&event.copy);
            }
        }
    }
}
