/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
#include "fbusphonet.h"


int FbusPhonet_SetState(struct FbusPhonet *p, unsigned char state)
{
    switch (state) {
    case 1:
    case 2:
    case 3:
    case 5:
    case 6:
        p->state = state;
        return 0;
    }
    p->state = 0;
    return 4;
}
