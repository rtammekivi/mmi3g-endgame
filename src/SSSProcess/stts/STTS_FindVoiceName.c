/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_08164cbc[], s_08164cc4[];

int STTS_FindVoiceName(struct SttsEngine *engine, const char **pos, char *voice, int size)
{
    char lang[512];
    char gender[512];
    int ret = 0;

    *voice = 0;
    STTS_ReadOption(s_08164cbc, lang, (const char *)pos);
    STTS_ReadOption(s_08164cc4, gender, (const char *)pos);
    ret = SttsConfig_FindVoice((struct SttsConfig *)engine->item, voice, size, lang, gender);
    if (ret != 0) {
    }
    return ret;
}
