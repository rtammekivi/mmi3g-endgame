/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

int prompterExtractOTDFileNamePath(struct PromptInst *inst, const unsigned char *config, dynstring_t **name,
                                   dynstring_t **path) __asm__("FUN_0805433c");

extern char s_0811ccf4[], s_0811cd38[], s_0811cd80[], s_0811cdc8[], s_0811ce10[], s_0811ce58[], s_0811ce9c[],
    s_0811cee0[], s_0811cf18[], s_0811cf60[], s_0811cfa4[], s_0811cfe8[], s_0811d024[], s_0811d068[], s_0811d06c[];

int prompterExtractOTDFileNamePath(struct PromptInst *inst, const unsigned char *config, dynstring_t **name,
                                   dynstring_t **path)
{
    int ret = 1;
    int done = 0;
    unsigned int len;
    char *dir;

    if (inst == 0 || inst->cdispatcher == 0) {
        ret = 6;
    } else if (config == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_0811ccf4);
        ret = 6;
    } else if (name == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_0811cd38);
        ret = 6;
    } else if (*name != 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_0811cd80);
        ret = 6;
    } else if (path == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_0811cdc8);
        ret = 6;
    } else if (*path != 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_0811ce10);
        ret = 6;
    } else {
        len = StarRec_PAL_strlen((const char *)config);
        if (len > 4 && (config[len - 1] == 'd' || config[len - 1] == 'D')
            && (config[len - 2] == 't' || config[len - 2] == 'T') && (config[len - 3] == 'o' || config[len - 3] == 'O')
            && config[len - 4] == '.') {
            len--;
            if (dynstring_init(name) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_0811ce58);
                ret = 9;
            } else {
                while (done != 1 && config[len] != '/' && config[len] != '\\') {
                    if (len != 0) {
                        len--;
                    } else {
                        if (dynstring_append(*name, (const char *)config) != 0) {
                            ret = 9;
                            CDispatcher_SendError2Router(inst->cdispatcher, s_0811ce9c);
                        }
                        done = 1;
                    }
                }
                if (len != 0) {
                    if (dynstring_append(*name, (const char *)config + len + 1) != 0) {
                        CDispatcher_SendError2Router(inst->cdispatcher, s_0811ce9c);
                        ret = 9;
                    } else {
                        dir = internStarRec_PAL_calloc(len + 2, 1);
                        if (dir == 0) {
                            CDispatcher_SendError2Router(inst->cdispatcher, s_0811cee0);
                            ret = 9;
                        } else if (StarRec_PAL_strncpy(dir, (const char *)config, len + 1) == 0) {
                            CDispatcher_SendError2Router(inst->cdispatcher, s_0811cf18);
                            ret = 9;
                        } else if (dynstring_init(path) != 0) {
                            CDispatcher_SendError2Router(inst->cdispatcher, s_0811cf60);
                            ret = 9;
                        } else if (dynstring_append(*path, dir) != 0) {
                            CDispatcher_SendError2Router(inst->cdispatcher, s_0811cfa4);
                            ret = 9;
                        }
                        if (dir != 0)
                            internStarRec_PAL_free(dir);
                    }
                } else if (config[0] == '/' || config[0] == '\\') {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_0811cfe8);
                    ret = 9;
                }
            }
        } else if (len > 1) {
            if (dynstring_init(path) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_0811cf60);
                ret = 9;
            } else if (dynstring_append(*path, (const char *)config) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_0811d024);
                ret = 9;
            } else if (config[len - 1] != '\\' && config[len - 1] != '/') {
                if (dynstring_append(*path, s_0811d068) != 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_0811d06c);
                    ret = 9;
                }
            }
        }
        if (ret != 1) {
            if (*name != 0)
                dynstring_deInit(name);
            if (*path != 0)
                dynstring_deInit(path);
        }
    }
    return ret;
}
