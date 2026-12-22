/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spellm.h"

int Spellm_Deinit(struct Spellm *spellm)
{
    if (spellm == 0)
        return 1;
    if (Spellm_CloseStream(spellm) != 0)
        return 5;
    Spellm_FreeData(spellm, 1);
    SPELLM_FREE(spellm->f128);
    SPELLM_FREE(spellm->wide);
    SPELLM_FREE(spellm->f124);
    SPELLM_FREE(spellm->f112);
    internStarRec_PAL_free(spellm);
    return 0;
}
