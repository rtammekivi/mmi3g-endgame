/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

struct PromptThreadData {
    unsigned int id;
    struct PromptInst *inst;
    int f8[4];
    char *data;
    unsigned int len;
    struct GCFStruct *gcf;
};

int prompterSetResetAMXMode(struct PromptInst *inst, int option) __asm__("FUN_08054a6c");
int StarRec_PAL_memcpy(void *d, const void *s, unsigned int n);

int prompterPlay_StartPrompterThread(struct PromptInst *inst, unsigned int id, const char *data, unsigned int len,
                                     struct GCFStruct *gcf) __asm__("FUN_08056e98");

extern char s_08121e58[], s_08121e9c[], s_08121ed4[], s_08121f18[], s_08121f60[], s_08121fb0[], s_08121ff0[],
    s_08122040[];

int prompterPlay_StartPrompterThread(struct PromptInst *inst, unsigned int id, const char *data, unsigned int len,
                                     struct GCFStruct *gcf)
{
    int ret = 9;
    int failed = 0;
    int rc;
    struct PromptThreadData *msg = 0;

    if (inst != 0 && inst->cdispatcher != 0) {
        if (id <= 2 || id == 7 || id == 8 || id == 9) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_08121ed4);
        } else if (data == 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_08121e58);
        } else if (len == 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_08121e9c);
        } else if (id == 5 && gcf == 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_08121ed4);
        } else {
            msg = internStarRec_PAL_calloc(1, sizeof(*msg));
            if (msg == 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_08121f18);
            } else {
                msg->data = internStarRec_PAL_calloc(len, 1);
                if (msg->data == 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_08121f60);
                } else if (StarRec_PAL_memcpy(msg->data, data, len) == 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_08121fb0);
                } else {
                    if (id != 5) {
                        if (prompterSetResetAMXMode(inst, 1) != 1) {
                            CDispatcher_SendError2Router(inst->cdispatcher, s_08121ff0);
                            failed = 1;
                        }
                    }
                    if (failed == 0) {
                        msg->id = id;
                        msg->inst = inst;
                        msg->f8[0] = 0;
                        msg->f8[1] = 0;
                        msg->f8[2] = 0;
                        msg->f8[3] = 0;
                        msg->len = len;
                        msg->gcf = gcf;
                        rc = MsgQueue_SendMsg(inst->queue, msg, 256);
                        if (rc != 0) {
                            if (rc == 4)
                                ret = 10;
                            if (id != 5) {
                                if (prompterSetResetAMXMode(inst, 0) != 1) {
                                    CDispatcher_SendError2Router(inst->cdispatcher, s_08122040);
                                }
                            }
                        } else
                            ret = 1;
                    }
                }
            }
            if (ret != 1) {
                if (msg != 0) {
                    if (msg->data != 0) {
                        internStarRec_PAL_free(msg->data);
                        msg->data = 0;
                    }
                    internStarRec_PAL_free(msg);
                }
            }
        }
    }
    return ret;
}
