/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spellm.h"

int WideText_CompareLength(const unsigned int *a, const unsigned int *b) __asm__("FUN_080d3140");
int Spellm_Init(struct Spellm **handle) __asm__("FUN_080d4994");

int Spellm_Init(struct Spellm **handle)
{
    struct Spellm *spellm;

    if (handle == 0)
        return 3;
    spellm = internStarRec_PAL_malloc(sizeof(struct Spellm));
    if (spellm == 0)
        return 4;
    Tts_Fill(spellm, 0, sizeof(struct Spellm));
    spellm->f36 = 1;
    spellm->f40 = 7;
    spellm->f44 = 5;
    spellm->f48 = 0;
    spellm->f52 = 4;
    spellm->charset = 4;
    spellm->f60 = 4;
    spellm->f200 = 0;
    spellm->f160 = 81;
    spellm->f184 = 240;
    spellm->f164 = 15000;
    spellm->f740 = 0;
    spellm->f736 = 0;
    spellm->f92 = 0;
    spellm->f744 = 0;
    spellm->f168 = 0;
    spellm->compare = WideText_CompareLength;
    spellm->f188 = 0;
    spellm->f192 = 0;
    spellm->replace2 = 0;
    spellm->f172 = 0;
    spellm->f176 = 0;
    spellm->replace = 0;
    spellm->f216 = 0;
    spellm->f84 = 0;
    spellm->f88 = 0;
    spellm->f116 = 0;
    spellm->f132 = 0;
    spellm->f136 = 0;
    spellm->f220 = 0x100000;
    spellm->f140 = 0;
    spellm->f144 = 0;
    spellm->rules.list = 0;
    spellm->f212 = 0;
    spellm->f96 = 0;
    spellm->f768 = 0;
    spellm->f772 = 0;
    spellm->f764 = 0;
    spellm->f756 = 0;
    spellm->f760 = 0;
    spellm->f780 = 0;
    Spellm_ResetList(spellm);
    spellm->f836 = 0;
    spellm->symbols = 0;
    spellm->starts = 0;
    spellm->f848 = 0;
    spellm->extraSymbols = 0;
    TtsBuffers_FreeUnits(spellm);
    spellm->stream = 0;
    spellm->f128 = internStarRec_PAL_malloc(822);
    if (spellm->f128 != 0)
        Tts_Fill(spellm->f128, 0, 822);
    spellm->wide = internStarRec_PAL_malloc(860);
    if (spellm->wide != 0)
        Tts_Fill(spellm->wide, 0, 860);
    spellm->f124 = internStarRec_PAL_malloc(860);
    if (spellm->f124 != 0)
        Tts_Fill(spellm->f124, 0, 860);
    spellm->f112 = internStarRec_PAL_malloc(804);
    if (spellm->f112 != 0)
        Tts_Fill(spellm->f112, 0, 804);
    if (spellm->f128 == 0 || spellm->wide == 0 || spellm->f124 == 0 || spellm->f112 == 0)
        return (Spellm_Deinit(spellm) != 0) + 4;
    *handle = spellm;
    return 0;
}
