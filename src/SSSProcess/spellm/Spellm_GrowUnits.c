/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spellm.h"

int Spellm_GrowUnits(struct Spellm *spellm, int unit, int textSize)
{
    void *p;
    int size;
    int i;

    unit++;
    textSize += 400;
    if (textSize > spellm->textSize) {
        size = (spellm->textSize * 3 >> 1) + 1000;
        if (size < textSize)
            size = textSize;
        p = internStarRec_PAL_realloc(spellm->text, size);
        if (p == 0)
            return 4;
        spellm->text = p;
        spellm->textSize = size;
    }
    if (unit > spellm->maxUnits) {
        size = (spellm->maxUnits * 3 >> 1) + 1000;
        if (size < unit)
            size = unit;
        p = internStarRec_PAL_realloc(spellm->bits, (size >> 3) * 4 + 4);
        if (p == 0)
            return 4;
        spellm->bits = p;
        p = internStarRec_PAL_realloc(spellm->f784, size * 2);
        if (p == 0)
            return 4;
        spellm->f784 = p;
        p = internStarRec_PAL_realloc(spellm->f788, size);
        if (p == 0)
            return 4;
        spellm->f788 = p;
        p = internStarRec_PAL_realloc(spellm->units,
                                      (spellm->bytesPerUnit >= 0 ? size * spellm->bytesPerUnit : size * 4) + 1);
        if (p == 0)
            return 4;
        spellm->units = p;
        for (i = spellm->maxUnits; i < size; i++) {
            spellm->f784[i] = 15001;
            spellm->f788[i] = 0;
        }
        spellm->maxUnits = size;
    }
    return 0;
}
