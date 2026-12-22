/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
#include "CISPosIo.h"

int getBasketCounter(int basket) __asm__("FUN_08e82c70");

int CISPosBasket::hasStart() const
{
    int counter = getBasketCounter(2);
    if (m_counter == counter)
        return 0;
    return 1;
}
