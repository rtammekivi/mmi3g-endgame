/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_08165200[];

static inline int TagName_IsValid(const struct TagName *entry)
{
    if (entry->name != 0)
        return 1;
    return 0;
}

int SttsConfig_GetDecoder(struct SttsConfig *config, int elem, struct DynString *name, int *first, int *second,
    const char **code)
{
    int ret = 0;
    unsigned int size = 0;
    const char *value = 0;
    struct TagName *entry;
    int found = 0;

    if (config == 0 || name == 0) {
        ret = 1;
    } else if (first == 0 || second == 0) {
        ret = 1;
    } else if (code == 0) {
        ret = 1;
    } else if (config->decoders == 0) {
        ret = 2;
    } else if (ConfigMgr_GetValueStringElem(config->mgr, config->voice->name, s_08165200, elem, &value, &size) != 0) {
        ret = 1;
    } else if (dynstring_reset(name) != 0) {
        ret = 1;
    } else if (dynstring_nappend(name, value, size) != 0) {
        ret = 1;
    } else {
        entry = config->decoders;
        while (found == 0 && TagName_IsValid(entry)) {
            if (StarRec_PAL_strcmp(entry->name, name->text) == 0) {
                found = 1;
                *first = entry->first;
                *second = entry->second;
                *code = entry->name;
            } else {
                entry++;
            }
        }
        if (found == 0)
            ret = 2;
    }
    return ret;
}

