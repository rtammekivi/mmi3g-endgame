/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

struct ConceptParam;
int StarRecUniConv_Init(void **conv, const char *charset, int a, int b, int c);
int StarRecUniConv_Deinit(void **conv);
int StarRecUniConv_UTF8ToX(void *conv, const char *in, void *out, unsigned int *len);
int StarRecUniConv_XToUTF8(void *conv, const void *in, char **out, unsigned int *len);
int prompterWcsCmp(const unsigned short *a, const unsigned short *b) __asm__("FUN_08057478");
int prompterSetResetAMXMode(struct PromptInst *inst, int option) __asm__("FUN_08054a6c");

extern char s_0812209c[], s_081220ac[], s_08122108[], s_08122158[], s_081221a0[], s_081221f0[], s_08122230[],
    s_08122274[], s_081222bc[], s_081222f4[], s_0812233c[], s_08122380[], s_081223c8[], s_08122408[], s_0812244c[];

extern cha;

static inline int prompterGetPromptID(struct PromptInst *inst, const unsigned short *name)
{
    struct PromptText *entry;

    if (name == 0)
        return -2;
    entry = inst->texts128;
    if (entry == 0)
        return -2;
    while (entry->text != 0) {
        if (prompterWcsCmp((const unsigned short *)entry->text, name) == 0)
            return entry->id;
        entry++;
    }
    return -1;
}

struct PromptThreadData {
    int id;
    struct PromptInst *inst;
    int promptId;
    int userlevel;
    struct ConceptParam **params;
    int numParams;
    char *data;
    unsigned int len;
    struct GCFStruct *gcf;
};

int prompterStartPrompterThread(struct PromptInst *inst, const char *conceptName, struct ConceptParam **params,
                                int numParams) __asm__("FUN_080574b0");

int prompterStartPrompterThread(struct PromptInst *inst, const char *conceptName, struct ConceptParam **params,
                                int numParams)
{
    unsigned short *name = 0;
    int ret = 1;
    struct PromptThreadData *msg = 0;
    unsigned int len = 0;
    void *conv = 0;
    int rc;

    if (inst == 0) {
        ret = 6;
    } else if (inst->cdispatcher == 0) {
        ret = 6;
    } else if (inst->userlevelMutex == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_081220ac);
        ret = 6;
    } else if (inst->queue == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_08122108);
        ret = 6;
    } else if (conceptName == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_08122158);
        ret = 6;
    } else if (params == 0 && numParams > 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_081221a0);
        ret = 6;
    } else if (params != 0 && numParams <= 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_081221a0);
        ret = 6;
    } else {
        msg = internStarRec_PAL_calloc(1, sizeof(*msg));
        if (msg == 0) {
            ret = 9;
            CDispatcher_SendError2Router(inst->cdispatcher, s_081221f0);
        } else {
            if (StarRecUniConv_Init(&conv, s_0812209c, 0, 0, 0) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_08122230);
                ret = 9;
            } else if (StarRecUniConv_UTF8ToX(conv, conceptName, &name, &len) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_08122274);
                ret = 9;
            } else if (len == 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_081222bc);
                ret = 9;
            } else {
                msg->promptId = prompterGetPromptID(inst, name);
            }
            if (name != 0) {
                internStarRec_PAL_free(name);
                name = 0;
            }
            if (conv != 0) {
                if (StarRecUniConv_Deinit(&conv) != 0) {
                    ret = 9;
                    CDispatcher_SendError2Router(inst->cdispatcher, s_081222f4);
                }
            }
            if (msg->promptId < 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_0812233c);
                ret = 9;
            } else {
                msg->id = 2;
                msg->inst = inst;
                msg->params = params;
                msg->numParams = numParams;
                msg->data = 0;
                msg->gcf = 0;
                StarRec_PAL_MutexWait(inst->userlevelMutex);
                msg->userlevel = inst->userlevel;
                StarRec_PAL_MutexSignal(inst->userlevelMutex);
                if (prompterSetResetAMXMode(inst, 1) != 1) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_08122380);
                    ret = 9;
                } else {
                    rc = MsgQueue_SendMsg(inst->queue, msg, 256);
                    if (rc != 0) {
                        if (rc == 4) {
                            CDispatcher_SendError2Router(inst->cdispatcher, s_081223c8);
                            ret = 10;
                        } else {
                            ret = 9;
                            CDispatcher_SendError2Router(inst->cdispatcher, s_08122408);
                        }
                        if (prompterSetResetAMXMode(inst, 0) != 1) {
                            CDispatcher_SendError2Router(inst->cdispatcher, s_0812244c);
                        }
                    }
                }
            }
            if (ret != 1) {
                if (msg != 0)
                    internStarRec_PAL_free(msg);
            }
        }
    }
    return ret;
}
