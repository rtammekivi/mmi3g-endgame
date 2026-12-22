/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

char *UdpList_GetNames(struct UdpList *list, int width)
{
    char *names = internStarRec_PAL_malloc(list->count * width * 2);
    int i;

    for (i = 0; i < list->count; i++)
        StarRec_PAL_strcpy(names + i * width, list->items[i].category);
    for (i = 0; i < list->count; i++)
        StarRec_PAL_strcpy(names + (list->count + i) * width, list->items[i].language);
    return names;
}
