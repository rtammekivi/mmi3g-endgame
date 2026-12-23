/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_081651ac[], s_081651ec[], s_081651f4[];

int ConfigMgr_GetPrefixElem(void *mgr, int elem, const char **text, unsigned int *size);
int SttsConfig_FindBinFile(struct SttsConfig *config, int *found) __asm__("FUN_080df7a4");
int StarRec_PAL_strcmp(const char *a, const char *b);
int SttsConfig_ListLanguages(struct SttsConfig *config, char *list, int size) __asm__("FUN_080e009c");

static inline int Languages_IsNew(char (*languages)[7], const char *language, int count)
{
    int i;

    if (*language == 0)
        return 0;
    for (i = 0; i < count; i++)
        if (StarRec_PAL_strcmp(languages[count], languages[i]) == 0)
            return 0;
    return 1;
}

int SttsConfig_ListLanguages(struct SttsConfig *config, char *list, int size)
{
    int ret = 0;
    char languages[30][7];
    const char *text = 0;
    unsigned int textSize = 0;
    int elem = 0;
    int nvoices = 0;
    char *language;
    unsigned int length = 0;
    const char *value = 0;
    int type = -1;
    int found = 0;
    int count = 0;
    int err;
    int i;
    char *out;

    if (config == 0 || list == 0 || size <= 0)
        return 1;
    language = languages[0];
    while (ret == 0 && (err = ConfigMgr_GetPrefixElem(config->mgr, elem, &text, &textSize)) == 0) {
        elem++;
        if (StarRec_PAL_strncmp(s_081651ec, text, 5) != 0)
            continue;
        nvoices++;
        if (dynstring_reset(config->voice) != 0 || dynstring_nappend(config->voice, text, textSize) != 0) {
            ret = 1;
            continue;
        }
        err = ConfigMgr_GetValueString(config->mgr, config->voice->name, s_081651ac, &value, &length);
        if (err == 0) {
            ret = SttsConfig_GetSynthesizer(config, 0, &type);
            if (ret == 0) {
                if (type == 1)
                    ret = SttsConfig_FindBinFile(config, &found);
                else if (type == 2)
                    ret = SttsConfig_FindBinFile(config, &found);
            }
            if (found == 1 && ret == 0) {
                if (length < 7 && count < 30) {
                    StarRec_PAL_memcpy(language, value, length);
                    language[length] = 0;
                    if (Languages_IsNew(languages, language, count)) {
                        count++;
                        language += 7;
                    }
                }
            }
        } else if (err != 9) {
            ret = 1;
        }
    }
    if (ret != 0)
        return ret;
    if (err != 9 && err != 0)
        ret = 1;
    if (ret != 0)
        return ret;
    if (nvoices == 0) {
        ret = 1;
    } else {
        *list = 0;
        out = list;
        for (i = 0; i < count; i++) {
            if (out > list + size - 7)
                ret = 1;
            else
                out += StarRec_PAL_sprintf(out, s_081651f4, languages[i]);
        }
        if (out > list) {
            out--;
            if (*out == ' ')
                *out = 0;
        }
    }
    return ret;
}
