/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btraw.h"

int btraw_ptrFree(void **pp) __asm__("FUN_08210ab8");
void btraw_peerFree(struct btraw_peer **pp) __asm__("FUN_08210ae4");
int btraw_peerRelease(struct btraw_peer **pp) __asm__("FUN_08210b18");

int btraw_ptrFree(void **pp)
{
    if (pp == 0)
        return 3;
    internStarRec_PAL_free(*pp);
    *pp = 0;
    return 0;
}

void btraw_peerFree(struct btraw_peer **pp)
{
    if (*pp != 0) {
        btraw_ptrFree(&(*pp)->addr);
        internStarRec_PAL_free(*pp);
        *pp = 0;
    }
}

int btraw_peerRelease(struct btraw_peer **pp)
{
    if (pp == 0)
        return 3;
    btraw_peerFree(pp);
    return 0;
}
