/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

void *prompterThread(void *arg) __asm__("FUN_0805ecb8");

int prompterInitPromptInst(struct PromptComp *comp, struct PromptInst **out, int index) __asm__("FUN_08054c9c");

extern char s_0811dc78[], s_0811dcb4[], s_0811dd04[], s_0811dd44[], s_0811dd78[], s_0811ddc8[], s_0811de18[],
    s_0811de6c[], s_0811deb4[], s_0811df00[], s_0811df50[], s_0811df84[], s_0811dfb8[], s_0811dffc[], s_0811e010[],
    s_0811e044[], s_0811e080[], s_0811e0bc[], s_0811e0f8[];

int prompterInitPromptInst(struct PromptComp *comp, struct PromptInst **out, int index)
{
    struct PromptInst *inst = 0;
    int ret = 1;
    dynstring_t *name = 0;

    if (comp == 0 || comp->cdispatcher == 0) {
        ret = 6;
    } else if (out == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_0811dc78);
        ret = 6;
    } else if (comp->params == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_0811dcb4);
        ret = 6;
    } else if (*out != 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_0811dd04);
        ret = 6;
    } else {
        *out = internStarRec_PAL_calloc(1, sizeof(struct PromptInst));
        if (*out == 0) {
            ret = 7;
            CDispatcher_SendError2Router(comp->cdispatcher, s_0811dd44);
        } else {
            inst = *out;
            inst->cdispatcher = comp->cdispatcher;
            inst->f72 = comp->f12;
            inst->f100 = comp->f4;
            inst->params = comp->params;
            inst->f188 = comp->f36;
            inst->f184 = comp->f32;
            inst->f180 = comp->f28;
            if (StarRec_PAL_MutexInit(&inst->runningMutex) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0811dd78);
                ret = 9;
            } else if (StarRec_PAL_MutexInit(&inst->shutdownMutex) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0811ddc8);
                ret = 9;
            } else if (StarRec_PAL_MutexInit(&inst->amxModeMutex) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0811de18);
                ret = 9;
            } else if (StarRec_PAL_SemaInit(&inst->aoWindowSema, comp->aoWindows) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0811de6c);
                ret = 9;
            } else if (StarRec_PAL_SemaInit(&inst->fragmentSema, 0) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0811deb4);
                ret = 9;
            } else if (StarRec_PAL_SemaInit(&inst->wait4ModeSwitch, 0) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0811df00);
                ret = 9;
            } else if (MsgQueue_Init(&inst->queue, 10) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0811df50);
                ret = 9;
            } else if (dynstring_init(&name) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0811df84);
                ret = 9;
            } else if (name == 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0811dfb8);
                ret = 9;
            } else if (dynstring_append(name, s_0811dffc, index) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0811e010);
                ret = 9;
            } else if (StarRec_DynArray_Init(&inst->domains, 0) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0811e044);
                ret = 9;
            } else if (StarRec_PAL_ThreadInit(&inst->thread, name->str, 3) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0811e080);
                ret = 9;
            } else if (StarRec_PAL_ThreadCreate(inst->thread, prompterThread, *out) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0811e0bc);
                ret = 9;
            }
        }
        if (name != 0) {
            if (dynstring_deInit(&name) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0811e0f8);
            }
        }
    }
    return ret;
}
