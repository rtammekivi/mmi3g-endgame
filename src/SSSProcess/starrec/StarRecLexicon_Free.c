/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

static inline void hmmFree(struct StarRecHmm *hmm)
{
    if (hmm != 0) {
        STARREC_FREE(hmm->f20);
        STARREC_FREE(hmm->f16);
    }
}

void StarRecLexicon_Free(struct StarRecLexicon **handle)
{
    struct StarRecLexicon *lexicon = *handle;

    if (lexicon != 0) {
        STARREC_FREE(lexicon->f4);
        STARREC_FREE(lexicon->f24);
        STARREC_FREE(lexicon->f32);
        STARREC_FREE(lexicon->f40);
        hmmFree(&lexicon->hmm);
        STARREC_FREE(lexicon->f44);
        STARREC_FREE(*handle);
    }
}
