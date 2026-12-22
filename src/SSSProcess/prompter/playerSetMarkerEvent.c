/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "player.h"

void *internStarRec_PAL_malloc(unsigned int size);
int GCFStruct_CreateEvnt(const char *addr, const char *name, struct GCFStruct **event);
int StarRec_LL_addLast(void *l, void *item);

struct PlayMarkerParam {
    int f0;
    const unsigned short *name;
};

int playerSetMarkerEvent(struct PlayMarkerParam *param, struct PromptInst *inst) __asm__("FUN_080652c0");

extern char s_08135e1c[], s_08135e54[], s_08135ea4[], s_08135efc[], s_08135f54[], s_08135fa8[], s_08136010[],
    s_0813607c[], s_081360c0[], s_08136100[], s_08136140[], s_08136180[], s_081361c0[], s_081361f8[], s_08136234[];

int playerSetMarkerEvent(struct PlayMarkerParam *param, struct PromptInst *inst)
{
    char *name = 0;
    struct GCFStruct *event = 0;
    int ret = 0;
    struct PromptMarker *marker;

    if (inst == 0) {
        ret = 1;
    } else if (inst->cdispatcher == 0) {
        ret = 1;
    } else if (param == 0) {
        ret = 1;
        CDispatcher_SendError2Router(inst->cdispatcher, s_08135e1c);
    } else if (param->name == 0) {
        ret = 1;
        CDispatcher_SendError2Router(inst->cdispatcher, s_08135e54);
    } else if (inst->f92 != 0) {
        ret = 1;
        CDispatcher_SendError2Router(inst->cdispatcher, s_08135ea4);
    } else if (inst->markerDelayMutex == 0) {
        ret = 1;
        CDispatcher_SendError2Router(inst->cdispatcher, s_08135efc);
    } else if (inst->gcf == 0) {
        ret = 1;
        CDispatcher_SendError2Router(inst->cdispatcher, s_08135f54);
    } else if (inst->gcf->dst == 0) {
        ret = 1;
        CDispatcher_SendError2Router(inst->cdispatcher, s_08135fa8);
    } else if (inst->gcf->dst[0] == 0) {
        ret = 1;
        CDispatcher_SendError2Router(inst->cdispatcher, s_08136010);
    } else {
        if (convertPRSTRING2GCFString(param->name, &name) != 1) {
            ret = 4;
            CDispatcher_SendError2Router(inst->cdispatcher, s_0813607c);
        } else if (name == 0) {
            ret = 4;
            CDispatcher_SendError2Router(inst->cdispatcher, s_081360c0);
        } else if (GCFStruct_CreateEvnt(inst->gcf->dst[0], name, &event) != 0) {
            ret = 4;
            CDispatcher_SendError2Router(inst->cdispatcher, s_08136100);
        } else {
            if (StarRec_PAL_MutexWait(inst->markerDelayMutex) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_08136140);
            }
            if (inst->f192 == 0 && inst->f196 == 0) {
                if (playerSendMarkerEvent(inst, &event) != 0) {
                    ret = 4;
                    CDispatcher_SendError2Router(inst->cdispatcher, s_08136180);
                }
            } else {
                inst->f92 = event;
                marker = internStarRec_PAL_malloc(sizeof(struct PromptMarker));
                if (marker == 0) {
                    ret = 4;
                    CDispatcher_SendError2Router(inst->cdispatcher, s_081361c0);
                } else {
                    marker->gcf = inst->f92;
                    marker->numPackets = inst->f192;
                    if (StarRec_LL_addLast(inst->markers, marker) != 0) {
                        marker->gcf = 0;
                        internStarRec_PAL_free(marker);
                        ret = 4;
                        CDispatcher_SendError2Router(inst->cdispatcher, s_081361f8);
                    }
                }
            }
            if (StarRec_PAL_MutexSignal(inst->markerDelayMutex) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_08136234);
            }
            if (ret != 0) {
                GCFStruct_FreeGCFStruct(inst->f92);
                inst->f92 = 0;
            }
            event = 0;
        }
        if (name != 0) {
            internStarRec_PAL_free(name);
            name = 0;
        }
    }
    return ret;
}
