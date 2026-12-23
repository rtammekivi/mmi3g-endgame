/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

struct ConfigName {
    const char *text;
    int length;
};

extern char s_081650fc[], s_081651ac[], s_081651ec[], s_081651f4[], s_081651f8[];

int ConfigMgr_GetPrefixElem(void *mgr, int elem, const char **text, unsigned int *size);
int SttsConfig_FindBinFile(struct SttsConfig *config, int *found) __asm__("FUN_080df7a4");

int SttsConfig_FindVoice(struct SttsConfig *config, void *voice, int size, const char *language, const char *gender)
{
    int type = -1;
    char *out;
    int ret = 0;
    const char *value = 0;
    const char *voiceGender = 0;
    char *names = voice;
    int elem = 0;
    const char *text = 0;
    unsigned int textSize = 0;
    int count = 0;
    unsigned int length = 0;
    int err;
    int found = 0;

    if (config == 0 || names == 0 || size <= 0 || language == 0 || gender == 0)
        return 1;
    *names = 0;
    out = names;
    while (ret == 0 && (err = ConfigMgr_GetPrefixElem(config->mgr, elem, &text, &textSize)) == 0) {
        elem++;
        if (StarRec_PAL_strncmp(s_081651ec, text, 5) != 0)
            continue;
        if (dynstring_reset(config->voice) != 0 || dynstring_nappend(config->voice, text, textSize) != 0) {
            ret = 1;
            continue;
        }
        err = ConfigMgr_GetValueString(config->mgr, config->voice->name, s_081650fc, &value, &length);
        if (err == 0)
            continue;
        if (err != 9) {
            ret = 1;
            continue;
        }
        count++;
        if (*language != 0) {
            err = ConfigMgr_GetValueString(config->mgr, config->voice->name, s_081651ac, &value, &length);
            if (err == 0) {
                if (StarRec_PAL_strncmp(language, value, length) != 0 || length != StarRec_PAL_strlen(language))
                    continue;
            } else {
                if (err == 9)
                    continue;
                ret = 1;
            }
        }
        if (ret != 0)
            return ret;
        if (*gender != 0) {
            err = ConfigMgr_GetValueString(config->mgr, config->voice->name, s_081651f8, &voiceGender, &length);
            if (err == 0) {
                if (StarRec_PAL_strncmp(gender, voiceGender, length) != 0 || length != StarRec_PAL_strlen(gender))
                    continue;
            } else if (err != 9) {
                ret = 1;
            }
        }
        if (ret != 0)
            return ret;
        ret = SttsConfig_GetSynthesizer(config, 0, &type);
        if (ret != 0)
            return ret;
        if (type == 1)
            ret = SttsConfig_FindBinFile(config, &found);
        else if (type == 2)
            ret = SttsConfig_FindBinFile(config, &found);
        if (ret != 0)
            return ret;
        if (found == 1) {
            if (out > names + size - ((struct ConfigName *)config->voice)->length + 5)
                ret = 1;
            else
                out += StarRec_PAL_sprintf(out, s_081651f4, config->voice->name + 5);
        }
    }
    if (ret != 0)
        return ret;
    if (err != 9 && err != 0)
        ret = 1;
    if (ret == 0) {
        if (count == 0) {
            ret = 1;
        } else {
            if (out > names)
                out--;
            *out = 0;
        }
    }
    return ret;
}
