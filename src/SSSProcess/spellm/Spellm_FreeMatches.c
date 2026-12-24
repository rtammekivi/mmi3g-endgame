/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spellm.h"

void Spellm_FreeMatches(struct Spellm *spellm)
{
    int i;

    spellm->bytesPerUnit = -1;
    if (spellm->f744 == 2) {
        TtsBuffers_Free(spellm);
        return;
    }
    internStarRec_PAL_free(spellm->f780);
    spellm->f780 = 0;
    spellm->f752 = 0;
    for (i = 0; i <= spellm->f44; i++) {
        if (spellm->f744 != 0)
            ((char *)spellm->f760)[i * spellm->f160] = 0;
        else
            ((int *)spellm->f760)[i * spellm->f160] = 0;
    }
    for (i = 0; i < spellm->f748; i++) {
        if (i <= spellm->f44) {
            ((int *)spellm->f756)[i] = i;
            spellm->f772[i].score = 32000 - (i >> 8);
            spellm->f772[i].f2 = 32000 - (i >> 8);
            spellm->f772[i].f4 = -i & 31;
            spellm->f772[i].f8 = 0xffffff;
            spellm->f772[i].f12 = 0;
            spellm->f772[i].f16 = 0;
        } else {
            ((int *)spellm->f756)[i] = spellm->f44 + 1;
        }
    }
    spellm->f772[spellm->f44 + 1].score = -1;
}
