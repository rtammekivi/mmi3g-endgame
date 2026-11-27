/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btlink.h"

void btlink_send(unsigned char c)
{
    bt_send(c);
}
