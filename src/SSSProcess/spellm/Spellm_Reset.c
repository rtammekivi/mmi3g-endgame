/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spellm.h"

int Spellm_Reset(struct Spellm *spellm, int all)
{
    if (spellm == 0)
        return 1;
    if (all != 0) {
        spellm->f876 = 0;
        TtsBuffers_FreeUnits(spellm);
        spellm->f72 = 0;
        *spellm->f112 = 0;
    }
    spellm->f64 = spellm->f164;
    spellm->rules.num = 0;
    spellm->f108 = 0;
    spellm->f872 = 0;
    TtsUtil_1812(spellm);
    if (spellm->f136 != 0)
        Spellm_FreeMatches(spellm);
    if (Spellm_CloseStream(spellm) != 0)
        return 5;
    return 0;
}
