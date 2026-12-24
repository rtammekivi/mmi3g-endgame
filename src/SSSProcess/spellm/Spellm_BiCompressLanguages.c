/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spellm.h"

int Spellm_BiCompressLanguages(struct Spellm *spellm, const int *langs, int num)
{
    int found;
    int i = 0;
    int lang;
    int ret;

    if (spellm == 0)
        return 1;
    ret = Spellm_CheckReady(spellm);
    if (ret != 0)
        return ret;
    if ((num != 0 && (langs == 0 || *langs == 0)) || num < 0 || num > 1)
        return 3;
    if (num == 0) {
        spellm->biCompressLang = 0;
        return 0;
    }
    lang = spellm->startLang;
    for (;;) {
        ret = Spellm_CheckLanguage(spellm, lang, *langs, &found);
        if (ret != 0)
            return ret;
        if (found != 0) {
            spellm->biCompressLang = lang;
            return 0;
        }
        if (i == spellm->numLangs)
            return 14;
        lang = Tts_ReadInt(spellm->langs + i * 4);
        i++;
    }
}
