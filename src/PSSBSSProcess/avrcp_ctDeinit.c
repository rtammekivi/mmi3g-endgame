/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpdev.h"

extern int avrcp_ctActive __asm__("d_083b6cc4");
extern unsigned avrcp_count[2] __asm__("d_083b6cc8");
extern struct a2dp_slot *avrcp_ctStreams __asm__("d_083b8b88");
extern void *avrcp_ctList __asm__("d_083b8b80");
int avrcp_stop(int role) __asm__("FUN_081dc6e8");

int avrcp_ctDeinit(void) __asm__("FUN_081dc860");

int avrcp_ctDeinit(void)
{
    int ret = 0;
    unsigned i = 0;

    if (avrcp_ctActive == 1) {
        for (i = 0; i < avrcp_count[0]; i++)
            if (avrcp_ctStreams[i].active) {
                ret = 5;
                break;
            }
        if (ret == 0) {
            if (avrcp_stop(1) != 0)
                ret = 5;
            else if (StarRec_LL_deInit(&avrcp_ctList) != 0)
                ret = 5;
            else {
                avrcp_ctActive = ret;
                avrcp_ctStreams = (void *)ret;
                avrcp_count[0] = -1;
            }
        }
    }
    return ret;
}
