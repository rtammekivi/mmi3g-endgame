/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "msg.h"

int SPMMsg_FreeStrings(struct SPMMsgString **strings)
{
    struct SPMMsgString *s;

    if (strings == 0 || *strings == 0)
        return 0;
    do {
        s = *strings;
        *strings = s->next;
        internStarRec_PAL_free(s->str);
        internStarRec_PAL_free(s);
    } while (*strings != 0);
    return 1;
}
