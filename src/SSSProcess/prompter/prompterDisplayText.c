/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

struct ConceptParam;
int StarRecUniConv_Init(void **conv, const char *charset, int a, int b, int c);
int StarRecUniConv_Deinit(void **conv);
int StarRecUniConv_UTF8ToX(void *conv, const char *in, void *out, unsigned int *len);
int StarRecUniConv_XToUTF8(void *conv, const void *in, char **out, unsigned int *len);
int prompterWcsCmp(const unsigned short *a, const unsigned short *b) __asm__("FUN_08057478");
int prompter_GetDisplayText(struct PromptInst *inst, int id, struct ConceptParam **params,
                            void **text) __asm__("FUN_080615f0");

extern char s_0812209c[], s_0812249c[], s_081224d0[], s_08122508[], s_08122544[], s_08122584[], s_081225b8[],
    s_081225f0[], s_08122628[], s_08122650[], s_08122688[], s_081226c0[], s_081226f8[];

static inline int prompterGetPromptID(struct PromptInst *inst, const unsigned short *name)
{
    struct PromptText *entry;

    if (name == 0)
        return -2;
    entry = inst->texts132;
    if (entry == 0)
        return -2;
    while (entry->text != 0) {
        if (prompterWcsCmp((const unsigned short *)entry->text, name) == 0)
            return entry->id;
        entry++;
    }
    return -1;
}

int prompterDisplayText(struct PromptInst *inst, const char *conceptName, struct ConceptParam **params, int numParams,
                        char **displayText) __asm__("FUN_08057708");

int prompterDisplayText(struct PromptInst *inst, const char *conceptName, struct ConceptParam **params, int numParams,
                        char **displayText)
{
    unsigned short *name = 0;
    int ret = 1;
    int id = 0;
    unsigned int len = 0;
    void *conv = 0;
    void *text = 0;

    if (inst == 0 || inst->cdispatcher == 0) {
        ret = 6;
    } else if (conceptName == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_0812249c);
        ret = 6;
    } else if (displayText == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_081224d0);
        ret = 6;
    } else if (*displayText != 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_08122508);
        ret = 6;
    } else if ((params == 0 && numParams > 0) || (params != 0 && numParams <= 0)) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_08122544);
        ret = 6;
    } else {
        if (StarRecUniConv_Init(&conv, s_0812209c, 0, 0, 0) != 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_08122584);
            ret = 9;
        } else if (StarRecUniConv_UTF8ToX(conv, conceptName, &name, &len) != 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_081225b8);
            ret = 9;
        } else if (len == 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_081225f0);
            ret = 9;
        } else {
            id = prompterGetPromptID(inst, name);
            if (name != 0) {
                internStarRec_PAL_free(name);
                name = 0;
            }
            len = 0;
            if (id < 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_08122628);
                ret = 9;
            } else if (prompter_GetDisplayText(inst, id, params, &text) != 1) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_08122650);
                ret = 9;
            } else if (StarRecUniConv_XToUTF8(conv, text, displayText, &len) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_08122688);
                ret = 9;
            } else if (len == 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_081226c0);
                ret = 9;
            }
            if (text != 0) {
                internStarRec_PAL_free(text);
                text = 0;
            }
        }
        if (conv != 0) {
            if (StarRecUniConv_Deinit(&conv) != 0) {
                ret = 9;
                CDispatcher_SendError2Router(inst->cdispatcher, s_081226f8);
            }
        }
        if (name != 0) {
            internStarRec_PAL_free(name);
            name = 0;
        }
    }
    return ret;
}
