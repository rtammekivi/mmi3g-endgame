/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spellm.h"

#define SPELLM_ALLOC(p, size)                  \
    do {                                       \
        int bytes = (size);                    \
                                               \
        (p) = internStarRec_PAL_malloc(bytes); \
        if ((p) != 0)                          \
            Tts_Fill((p), 0, bytes);           \
    } while (0)

static inline int GetRowsSize(struct Spellm *spellm)
{
    int size = spellm->f160 * (spellm->f44 + 2);

    if (spellm->f744 == 0)
        size *= 4;
    return size;
}

static inline int CreateHash(struct Spellm *spellm)
{
    if (spellm->f744 == 2)
        return 0;
    for (spellm->f748 = 3; spellm->f748 <= spellm->f44;)
        spellm->f748 = spellm->f748 * 2 + 1;
    spellm->f756 = internStarRec_PAL_malloc(spellm->f748 * 4);
    if (spellm->f756 == 0)
        return 4;
    Tts_Fill(spellm->f756, 0, spellm->f748 * 4);
    spellm->f768 = internStarRec_PAL_malloc(spellm->f748 * 4);
    if (spellm->f768 == 0)
        return 4;
    Tts_Fill(spellm->f768, 0, spellm->f748 * 4);
    spellm->f760 = internStarRec_PAL_malloc(GetRowsSize(spellm));
    if (spellm->f760 == 0)
        return 4;
    Tts_Fill(spellm->f760, 0, GetRowsSize(spellm));
    spellm->f772 = internStarRec_PAL_malloc((spellm->f44 + 2) * sizeof(struct SpellmMatch));
    if (spellm->f772 == 0)
        return 4;
    Tts_Fill(spellm->f772, 0, (spellm->f44 + 2) * sizeof(struct SpellmMatch));
    spellm->f764 = internStarRec_PAL_malloc(spellm->f44 * 4);
    if (spellm->f764 == 0)
        return 4;
    Tts_Fill(spellm->f764, 0, spellm->f44 * 4);
    Spellm_FreeMatches(spellm);
    return 0;
}

int Spellm_CheckReady(struct Spellm *spellm)
{
    int err;

    if (spellm->f136 != 0)
        return 0;
    err = CreateHash(spellm);
    if (err == 0) {
        SPELLM_ALLOC(spellm->f116, spellm->f160 * 4 + 4);
        if (spellm->f116 == 0) {
            err = 4;
            goto fail;
        }
        SPELLM_ALLOC(spellm->f132, spellm->f160 * 2);
        if (spellm->f132 == 0) {
            err = 4;
            goto fail;
        }
        SPELLM_ALLOC(spellm->f136, spellm->f160 * 4);
        if (spellm->f136 == 0) {
            err = 4;
            goto fail;
        }
        SPELLM_ALLOC(spellm->f140, spellm->f160 * 2);
        if (spellm->f140 == 0) {
            err = 4;
            goto fail;
        }
        SPELLM_ALLOC(spellm->f144, (spellm->f184 * 2 + 2) * spellm->f160);
        if (spellm->f144 == 0) {
            err = 4;
            goto fail;
        }
        SPELLM_ALLOC(spellm->rules.list, spellm->f184 * 24);
        if (spellm->rules.list == 0) {
            err = 4;
            goto fail;
        }
        SPELLM_ALLOC(spellm->f188, spellm->f184 * 2 + 4);
        if (spellm->f188 == 0) {
            err = 4;
            goto fail;
        }
        SPELLM_ALLOC(spellm->f192, spellm->f184 * 2 + 4);
        if (spellm->f192 == 0) {
            err = 4;
            goto fail;
        }
        err = Spellm_UpdateList(spellm, 0);
        if (err == 0)
            return Spellm_Reset(spellm, 0);
    }
fail:
    Spellm_FreeData(spellm, 0);
    return err;
}
