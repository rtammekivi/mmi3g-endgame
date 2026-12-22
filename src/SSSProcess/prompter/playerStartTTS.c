/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "player.h"

int StarRec_DecoderMgr_SetParam(void *mgr, void *decoder, const char *name, const char *value) __asm__("FUN_0809e9a0");
int itostr(int value, char **out);

struct PlayTTSParam {
    const unsigned short *string;
};

int playerStartTTS(struct PlayTTSParam *param, struct PromptInst *inst) __asm__("FUN_0806353c");

extern char s_08133aac[], s_08133b00[], s_08133b48[], s_08133b90[], s_08133bc4[], s_08133c04[], s_08133c40[],
    s_08133c7c[], s_08133cbc[], s_08133ce8[], s_08133cf8[], s_08133d44[], s_08133d78[];

int playerStartTTS(struct PlayTTSParam *param, struct PromptInst *inst)
{
    char *text = 0;
    char *scrapTime = 0;
    int ret = 0;

    if (inst == 0) {
        ret = 1;
    } else if (inst->cdispatcher == 0) {
        ret = 1;
    } else if (inst->shutdownMutex == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_08133aac);
        ret = 1;
    } else if (inst->f100 == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_08133b00);
        ret = 1;
    } else if (inst->ttsDecoder == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_08133b48);
        ret = 1;
    } else if (param == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_08133b90);
        ret = 1;
    } else if (param->string == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_08133bc4);
        ret = 1;
    } else {
        if (StarRec_PAL_MutexWait(inst->shutdownMutex) != 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_08133c04);
        }
        if (inst->shutdownRunning != 1 && inst->f252 != 1 && inst->aborted != 1) {
            if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_08133c40);
            }
            if (convertPRSTRING2GCFString(param->string, &text) != 1) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_08133c7c);
                ret = 4;
            } else {
                if (inst->f204 != 0) {
                    if (itostr(inst->f204, &scrapTime) != 1) {
                        CDispatcher_SendError2Router(inst->cdispatcher, s_08133cbc);
                    } else {
                        if (StarRec_DecoderMgr_SetParam(inst->f100, inst->ttsDecoder, s_08133ce8, scrapTime) != 0) {
                            CDispatcher_SendError2Router(inst->cdispatcher, s_08133cf8);
                        }
                        if (scrapTime != 0) {
                            internStarRec_PAL_free(scrapTime);
                            scrapTime = 0;
                        }
                    }
                }
                ret = playerPlayTTS(text, inst);
                if (ret != 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_08133d44);
                }
                if (text != 0) {
                    internStarRec_PAL_free(text);
                    text = 0;
                }
            }
        } else {
            if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_08133c40);
            }
            if (inst->f92 != 0) {
                if (playerRemoveLastSetMarkerLL(inst) != 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_08133d78);
                }
                inst->f92 = 0;
            }
        }
        if (ret != 0) {
            if (inst->f92 != 0) {
                if (playerRemoveLastSetMarkerLL(inst) != 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_08133d78);
                }
                inst->f92 = 0;
            }
        }
    }
    return ret;
}
