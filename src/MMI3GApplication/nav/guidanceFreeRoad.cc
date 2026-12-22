/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/nav */
#include "CRGRouteList.h"

int isBlocked(CRGRouteList *list, int index) __asm__("FUN_0829756c");
int isTurnOff(CRGRouteList *list, int index) __asm__("FUN_0829853c");
int isPassable(CRGRouteList *list, int index) __asm__("FUN_082985bc");
int isJunction(CRGRouteList *list, int index) __asm__("FUN_0829857c");

int leadsToTurnOff(void *caller, CRGRouteList *list, int index) __asm__("FUN_082971d8");

int leadsToTurnOff(void *caller, CRGRouteList *list, int index)
{
    short others = 0;
    short junctions = 0;
    for (; !list->isEnd(index); index++) {
        if (others > 30)
            break;
        if (junctions > 60)
            break;
        if (isBlocked(list, index))
            break;
        if (isTurnOff(list, index))
            return 1;
        if (!isPassable(list, index))
            break;
        if (isJunction(list, index)) {
            junctions++;
            continue;
        }
        others++;
    }
    return 0;
}
