/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpdev.h"

extern int avrcp_tgActive __asm__("d_083b6cc0");
extern unsigned avrcp_count[2] __asm__("d_083b6cc8");
extern struct a2dp_slot *avrcp_tgStreams __asm__("d_083b8b8c");
extern void *avrcp_tgConns __asm__("d_083b8b84");
int avrcp_stop(int role) __asm__("FUN_081dc6e8");

int avrcp_tgDeinit(void) __asm__("FUN_081dc7d4");

int avrcp_tgDeinit(void)
{
    int ret = 0;
    unsigned i = 0;

    if (avrcp_tgActive == 1) {
        for (i = 0; i < avrcp_count[1]; i++)
            if (avrcp_tgStreams[i].active) {
                ret = 5;
                break;
            }
        if (ret == 0) {
            if (avrcp_stop(0) != 0)
                ret = 5;
            else if (StarRec_LL_deInit(&avrcp_tgConns) != 0)
                ret = 5;
            else {
                avrcp_tgActive = ret;
                avrcp_tgStreams = (void *)ret;
                avrcp_count[1] = -1;
            }
        }
    }
    return ret;
}
