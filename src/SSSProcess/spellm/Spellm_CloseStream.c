/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spellm.h"

int Spellm_CloseStream(struct Spellm *spellm)
{
    struct SpellmBuffers *buffers;
    unsigned int handle = (unsigned int)spellm->stream;

    if (handle != 0) {
        buffers = &((struct SpellmStream *)handle)->buffers;
        if (((struct SpellmStream *)handle)->open != 0 && inflateEnd(&((struct SpellmStream *)handle)->zstream) != 0)
            return 5;
        internStarRec_PAL_free(buffers->symbols);
        internStarRec_PAL_free(buffers->best);
        internStarRec_PAL_free(buffers->parents);
        internStarRec_PAL_free(buffers->rows);
        internStarRec_PAL_free(spellm->stream);
        spellm->stream = 0;
    }
    return 0;
}
