/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

int prompterDeInitPromptInst(struct PromptInst **pinst) __asm__("FUN_08056500");
int StarRec_DecoderMgr_DeInit(void **mgr) __asm__("FUN_0809ea68");

int prompterDeInit(struct PromptComp **pcomp) __asm__("FUN_08056c64");

extern char s_08121bdc[], s_08121c08[], s_08121c50[], s_08121c98[], s_08121ccc[], s_08121d14[], s_08121d40[],
    s_08121d70[], s_08121d9c[], s_08121de0[], s_08121e14[];

int prompterDeInit(struct PromptComp **pcomp)
{
    struct PromptComp *comp = 0;
    struct PromptInst *inst = 0;
    void *decoder = 0;
    int empty = 0;
    int ret = 0;
    int rc;

    if (pcomp == 0 || *pcomp == 0) {
        ret = 1;
    } else {
        comp = *pcomp;
        if (comp->cdispatcher == 0) {
            ret = 1;
        } else {
            if (comp->systemcalls != 0) {
                if (StarRec_LL_deInit(&comp->systemcalls) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(comp->cdispatcher, s_08121bdc);
                }
            }
            if (comp->instances != 0) {
                if (StarRec_LL_isEmpty(comp->instances, &empty) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(comp->cdispatcher, s_08121c08);
                }
                if (empty == 0) {
                    if (StarRec_LL_getFirst(comp->instances, &inst) != 0) {
                        ret = 1;
                        CDispatcher_SendError2Router(comp->cdispatcher, s_08121c50);
                    } else {
                        while (inst != 0) {
                            if (prompterDeInitPromptInst(&inst) != 1) {
                                ret = 1;
                                CDispatcher_SendError2Router(comp->cdispatcher, s_08121c98);
                                inst = 0;
                            } else {
                                inst = 0;
                                rc = StarRec_LL_getNext(comp->instances, &inst);
                                if (rc != 0 && rc != 3) {
                                    ret = 1;
                                    CDispatcher_SendError2Router(comp->cdispatcher, s_08121ccc);
                                    inst = 0;
                                }
                            }
                        }
                    }
                }
            }
            if (comp->decoders != 0) {
                if (StarRec_LL_isEmpty(comp->decoders, &empty) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(comp->cdispatcher, s_08121d14);
                }
                if (empty == 0) {
                    if (StarRec_LL_getFirst(comp->decoders, &decoder) != 0) {
                        ret = 1;
                        CDispatcher_SendError2Router(comp->cdispatcher, s_08121d40);
                    } else {
                        while (decoder != 0) {
                            internStarRec_PAL_free(decoder);
                            decoder = 0;
                            rc = StarRec_LL_getNext(comp->decoders, &decoder);
                            if (rc != 0 && rc != 3) {
                                ret = 1;
                                CDispatcher_SendError2Router(comp->cdispatcher, s_08121d70);
                                decoder = 0;
                            }
                        }
                    }
                }
                if (comp->decoders != 0) {
                    if (StarRec_LL_deInit(&comp->decoders) != 0) {
                        ret = 1;
                        CDispatcher_SendError2Router(comp->cdispatcher, s_08121d9c);
                    }
                }
            }
            if (comp->f4 != 0) {
                if (StarRec_DecoderMgr_DeInit(&comp->f4) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(comp->cdispatcher, s_08121de0);
                }
                comp->f4 = 0;
            }
            if (comp->f8 != 0) {
                internStarRec_PAL_free((void *)comp->f8);
                comp->f8 = 0;
            }
            if (comp->instances != 0) {
                if (StarRec_LL_deInit(&comp->instances) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_08121e14);
                    ret = 1;
                }
            }
        }
        internStarRec_PAL_free(*pcomp);
        *pcomp = 0;
    }
    if (ret != 0)
        ret = 0;
    return ret;
}
