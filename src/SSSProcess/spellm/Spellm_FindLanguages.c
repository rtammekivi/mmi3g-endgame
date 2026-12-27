/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spellm.h"

int Spellm_FindLanguages(struct Spellm *spellm, const int *langs, int num, void ***names, int *count)
    __asm__("FUN_080d4024");

int Spellm_FindLanguages(struct Spellm *spellm, const int *langs, int num, void ***names, int *count)
{
    int version;
    int total;
    int wide;
    int lang;
    int found;
    int j;
    int k;
    int n;
    int text[7];
    int i;
    int ret;
    int variant;

    total = 1;
    n = 0;
    if (spellm == 0)
        return 1;
    ret = Spellm_CheckReady(spellm);
    if (ret != 0)
        return ret;
    if ((num != 0 && langs == 0) || num < 0 || num > 1000 || names == 0 || count == 0)
        return 3;
    if (spellm->f736 != 0) {
        internStarRec_PAL_free(*spellm->f736);
        *spellm->f736 = 0;
    }
    SPELLM_FREE(spellm->f736);
    spellm->f736 = internStarRec_PAL_malloc((spellm->numLangs + 1) * sizeof(void *));
    if (spellm->f736 == 0)
        return 4;
    Tts_Fill(spellm->f736, 0, (spellm->numLangs + 1) * sizeof(void *));
    wide = spellm->f60 == 1000;
    *spellm->f736 = internStarRec_PAL_malloc((spellm->numLangs + 1) * (wide ? 14 : 7));
    if (*spellm->f736 == 0)
        return 4;
    Tts_Fill(*spellm->f736, 0, (spellm->numLangs + 1) * (wide ? 14 : 7));
    for (j = 1; j <= spellm->numLangs; j++)
        spellm->f736[j] = wide ? (char *)spellm->f736[0] + j * 14 : (char *)spellm->f736[0] + j * 7;
    if (num != 0)
        total = num;
    i = 0;
    lang = spellm->startLang;
    for (;;) {
        for (j = 0; j < total; j++) {
            found = 1;
            if (num != 0) {
                ret = Spellm_CheckLanguage(spellm, lang, langs[j], &found);
                if (ret != 0)
                    return ret;
            }
            if (found != 0) {
                if (Spellm_UnpackLanguage(lang, text, &version, &variant) != 0)
                    return 6;
                for (k = 0; k < 7; k++) {
                    if (wide)
                        ((short **)spellm->f736)[n][k] = text[k];
                    else
                        ((char **)spellm->f736)[n][k] = text[k];
                }
                n++;
                break;
            }
        }
        if (i == spellm->numLangs)
            break;
        lang = Tts_ReadInt(spellm->langs + i * 4);
        i++;
    }
    *names = spellm->f736;
    *count = n;
    return 0;
}
