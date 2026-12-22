/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

int StarRecRef_Release(struct StarRecRef **refs, void *owner)
{
    int found = -1;
    int i;

    for (i = 0; i < 64; i++) {
        if (refs[i] != 0 && refs[i]->owner == owner) {
            found = i;
            break;
        }
    }
    if (found == -1)
        return -1;
    if (--refs[found]->refs != 0)
        return -1;
    STARREC_FREE(refs[found]->name);
    STARREC_FREE(refs[found]->data);
    STARREC_FREE(refs[found]);
    return found;
}
