/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "player.h"

int StarRec_LL_getLast(void *l, void *item);
int StarRec_LL_removeLast(void *l);

extern char s_081325cc[], s_08132614[], s_08132658[], s_0813269c[], s_081326e0[], s_08132728[], s_08132770[];

int playerRemoveLastSetMarkerLL(struct PromptInst *inst)
{
    struct PromptMarker *marker = 0;
    int empty = 1;
    int ret = 0;

    if (inst == 0 || inst->markers == 0 || inst->markerDelayMutex == 0) {
        ret = 1;
    } else {
        if (StarRec_PAL_MutexWait(inst->markerDelayMutex) != 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_081325cc);
        }
        if (StarRec_LL_isEmpty(inst->markers, &empty) != 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_08132614);
            ret = 4;
        } else if (empty != 1) {
            if (StarRec_LL_getLast(inst->markers, &marker) != 0) {
                ret = 4;
                CDispatcher_SendError2Router(inst->cdispatcher, s_08132658);
            } else if (marker == 0) {
                ret = 4;
                CDispatcher_SendError2Router(inst->cdispatcher, s_0813269c);
            } else {
                if (marker->gcf != 0) {
                    if (GCFStruct_FreeGCFStruct(marker->gcf) != 0) {
                        ret = 4;
                        CDispatcher_SendError2Router(inst->cdispatcher, s_081326e0);
                    }
                }
                internStarRec_PAL_free(marker);
                marker = 0;
                if (StarRec_LL_removeLast(inst->markers) != 0) {
                    ret = 4;
                    CDispatcher_SendError2Router(inst->cdispatcher, s_08132728);
                }
            }
        }
        if (StarRec_PAL_MutexSignal(inst->markerDelayMutex) != 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_08132770);
        }
    }
    return ret;
}
