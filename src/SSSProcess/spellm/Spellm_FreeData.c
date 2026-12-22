/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spellm.h"

void Spellm_FreeData(struct Spellm *spellm, int all)
{
    int ret;

    SPELLM_FREE(spellm->f756);
    SPELLM_FREE(spellm->f768);
    SPELLM_FREE(spellm->f760);
    SPELLM_FREE(spellm->f772);
    SPELLM_FREE(spellm->f764);
    SPELLM_FREE(spellm->f780);
    TtsBuffers_Free(spellm);
    SPELLM_FREE(spellm->rules.list);
    SPELLM_FREE(spellm->f188);
    SPELLM_FREE(spellm->f192);
    SPELLM_FREE(spellm->f132);
    SPELLM_FREE(spellm->f136);
    SPELLM_FREE(spellm->f140);
    SPELLM_FREE(spellm->f144);
    SPELLM_FREE(spellm->f116);
    SPELLM_FREE(spellm->f84);
    SPELLM_FREE(spellm->f88);
    SPELLM_FREE(spellm->f96);
    SPELLM_FREE(spellm->replace);
    SPELLM_FREE(spellm->replace2);
    SPELLM_FREE(spellm->f212);
    SPELLM_FREE(spellm->f216);
    if (spellm->f736 != 0)
        SPELLM_FREE(*spellm->f736);
    SPELLM_FREE(spellm->f736);
    if (Spellm_Reset(spellm, all) != 0)
        return;
}
