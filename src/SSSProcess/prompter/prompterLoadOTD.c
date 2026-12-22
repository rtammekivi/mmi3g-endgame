/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

int StarRec_IoFileCRCInit(void **file, const char *name, int a, int b);
int StarRec_IoFileClose(void **file);
int StarRec_BStrOpen(void **bstr, void *file, int a, unsigned int tag, int b);
int StarRec_BStrClose(void **bstr);
int prompterAbort(struct PromptInst *inst) __asm__("FUN_0805614c");
int prompterSendInfo(struct PromptInst *inst, const char *text, const char *arg) __asm__("FUN_080548b8");
void OTD_FreeConceptStringArray(const char ***table) __asm__("FUN_080e611c");
void OTD_FreeConceptNames(struct PromptText **table) __asm__("FUN_080e6164");
void OTD_FreeConceptArray(void **data) __asm__("FUN_080e61b0");
int OTD_LoadConceptArray(void *bstr, void **data, unsigned int tag) __asm__("FUN_080e6054");
int OTD_LoadConceptNames(void *bstr, struct PromptText **table, unsigned int tag) __asm__("FUN_080e6244");
int OTD_LoadConceptStringArray(void *bstr, const char ***table, unsigned int tag) __asm__("FUN_080e6338");

int prompterLoadOTD(struct PromptInst *inst, const unsigned char *fileName,
                    const char *filePath) __asm__("FUN_08057904");

extern char s_0811e534[], s_0812272c[], s_0812277c[], s_081227b4[], s_081227ec[], s_0812281c[], s_08122850[],
    s_08122878[], s_081228a4[], s_081228d8[], s_0812290c[], s_08122934[], s_0812296c[], s_08122998[], s_081229e4[],
    s_08122a34[], s_08122a84[], s_08122ad8[], s_08122b2c[], s_08122b84[], s_08122bb0[];

int prompterLoadOTD(struct PromptInst *inst, const unsigned char *fileName, const char *filePath)
{
    void *file = 0;
    void *bstr = 0;
    dynstring_t *path = 0;
    int abort = 0;
    int skip = 0;
    int ret = 1;

    if (inst == 0 || inst->cdispatcher == 0) {
        ret = 6;
    } else if (inst->runningMutex == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_0812272c);
        ret = 6;
    } else if (fileName == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_0812277c);
        ret = 6;
    } else if (filePath == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_081227b4);
        ret = 6;
    } else {
        if (StarRec_PAL_MutexWait(inst->runningMutex) != 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_081227ec);
        }
        if (inst->running == 1) {
            if (inst->runningDomain != 0) {
                if (StarRec_PAL_strcmp(inst->runningDomain, s_0811e534) == 0)
                    abort = 1;
            }
            if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_0812281c);
            }
            if (abort == 1) {
                if (prompterAbort(inst) != 1) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_08122850);
                    ret = 9;
                }
            }
        } else {
            if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_0812281c);
            }
        }
        if (ret == 1) {
            if (dynstring_init(&path) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_08122878);
                ret = 9;
            } else if (dynstring_append(path, filePath) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_081228a4);
                ret = 9;
            } else {
                if (fileName[0] == '/' || fileName[0] == 92)
                    skip = 1;
                if (dynstring_append(path, (const char *)fileName + skip) != 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_081228d8);
                    ret = 9;
                } else if (StarRec_IoFileCRCInit(&file, path->str, 0, 2) != 0) {
                    if (prompterSendInfo(inst, s_0812290c, path->str) != 1) {
                        CDispatcher_SendError2Router(inst->cdispatcher, s_08122934);
                    }
                    ret = 12;
                } else if (StarRec_BStrOpen(&bstr, file, 0, 0x4f544430, 1) != 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_0812296c);
                    ret = 9;
                } else {
                    if (inst->otdLoaded == 1) {
                        if (inst->f168 != 0)
                            OTD_FreeConceptArray(&inst->f168);
                        if (inst->f172 != 0)
                            OTD_FreeConceptArray(&inst->f172);
                        if (inst->prompts != 0)
                            OTD_FreeConceptStringArray(&inst->prompts);
                        if (inst->prompts144 != 0)
                            OTD_FreeConceptStringArray(&inst->prompts144);
                        if (inst->prompts148 != 0)
                            OTD_FreeConceptStringArray(&inst->prompts148);
                        if (inst->prompts148 != 0)
                            OTD_FreeConceptStringArray(&inst->prompts148);
                        if (inst->prompts152 != 0)
                            OTD_FreeConceptStringArray(&inst->prompts152);
                        if (inst->texts128 != 0)
                            OTD_FreeConceptNames(&inst->texts128);
                        if (inst->texts132 != 0)
                            OTD_FreeConceptNames(&inst->texts132);
                        if (inst->texts != 0)
                            OTD_FreeConceptNames(&inst->texts);
                        inst->otdLoaded = 0;
                    }
                    if (OTD_LoadConceptArray(bstr, &inst->f168, 0x434e5054) != 1) {
                        CDispatcher_SendError2Router(inst->cdispatcher, s_08122998);
                    } else {
                        if (OTD_LoadConceptStringArray(bstr, &inst->prompts, 0x46494c45) != 1) {
                            CDispatcher_SendError2Router(inst->cdispatcher, s_081229e4);
                        }
                        if (OTD_LoadConceptStringArray(bstr, &inst->prompts148, 0x54545353) != 1) {
                            CDispatcher_SendError2Router(inst->cdispatcher, s_08122a34);
                        }
                        if (OTD_LoadConceptStringArray(bstr, &inst->prompts152, 0x4d41524b) != 1) {
                            CDispatcher_SendError2Router(inst->cdispatcher, s_08122a84);
                        }
                        OTD_LoadConceptNames(bstr, &inst->texts128, 0x434e414d);
                        OTD_LoadConceptNames(bstr, &inst->texts, 0x56454354);
                    }
                    if (OTD_LoadConceptArray(bstr, &inst->f172, 0x44545854) != 1) {
                        CDispatcher_SendError2Router(inst->cdispatcher, s_08122ad8);
                    } else {
                        if (OTD_LoadConceptStringArray(bstr, &inst->prompts144, 0x44535452) != 1) {
                            CDispatcher_SendError2Router(inst->cdispatcher, s_08122b2c);
                        }
                        OTD_LoadConceptNames(bstr, &inst->texts132, 0x444e414d);
                    }
                    if (inst->f168 != 0 || inst->f172 != 0)
                        inst->otdLoaded = 1;
                    inst->userlevel = 0;
                }
                if (bstr != 0) {
                    if (StarRec_BStrClose(&bstr) != 0) {
                        CDispatcher_SendError2Router(inst->cdispatcher, s_08122b84);
                    }
                }
                if (file != 0) {
                    if (StarRec_IoFileClose(&file) != 0) {
                        CDispatcher_SendError2Router(inst->cdispatcher, s_08122bb0);
                    }
                }
            }
            if (path != 0)
                dynstring_deInit(&path);
        }
    }
    return ret;
}
