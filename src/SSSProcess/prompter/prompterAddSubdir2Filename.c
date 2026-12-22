/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

int prompterAddSubdir2Filename(struct PromptInst *inst, const char *name, char **path) __asm__("FUN_08053f4c");

extern char s_0811c728[], s_0811c770[], s_0811c7c0[], s_0811c814[], s_0811c848[], s_0811c880[], s_0811c8b8[],
    s_0811c8fc[];

int prompterAddSubdir2Filename(struct PromptInst *inst, const char *name, char **path)
{
    int ret = 0;
    unsigned int len;

    if (inst != 0 && inst->cdispatcher != 0) {
        if (name == 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_0811c728);
        } else if (path == 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_0811c770);
        } else if (*path != 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_0811c7c0);
        } else {
            len = StarRec_PAL_strlen(name);
            if (len != 0) {
                if (inst->subdir != 0)
                    len += StarRec_PAL_strlen(inst->subdir->str);
                *path = internStarRec_PAL_calloc(len + 1, 1);
                if (*path == 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_0811c814);
                } else {
                    if (inst->subdir != 0) {
                        if (StarRec_PAL_strcpy(*path, inst->subdir->str) == 0) {
                            CDispatcher_SendError2Router(inst->cdispatcher, s_0811c848);
                        } else if (StarRec_PAL_strcat(*path, name) == 0) {
                            CDispatcher_SendError2Router(inst->cdispatcher, s_0811c880);
                        } else
                            ret = 1;
                    } else if (StarRec_PAL_strcpy(*path, name) == 0) {
                        CDispatcher_SendError2Router(inst->cdispatcher, s_0811c8b8);
                    } else
                        ret = 1;
                    if (ret == 0) {
                        internStarRec_PAL_free(*path);
                        *path = 0;
                    }
                }
            } else {
                CDispatcher_SendError2Router(inst->cdispatcher, s_0811c8fc);
            }
        }
    }
    return ret;
}
