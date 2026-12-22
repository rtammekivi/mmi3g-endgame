/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

void internStarRec_PAL_free(void *data);
void bitarray_free(struct bitarray *bits);
void Srec_142(struct SrecPhon *phon) __asm__("FUN_080c61a0");
void SAIPDevCBData_2375(struct SrecFeatures **features) __asm__("FUN_08100c94");
void Srec_FreeLexicon(struct SrecLexicon **lexicon) __asm__("FUN_08103778");
void Decoder_Free(struct SrecModels **models) __asm__("FUN_0810d9a4");
void Srec_FreePhon(struct SrecPhon **handle) __asm__("FUN_080c5c78");

void Srec_FreePhon(struct SrecPhon **handle)
{
    struct SrecPhon *phon = *handle;
    int i;

    if (!phon)
        return;
    internStarRec_PAL_free(phon->history.levels);
    phon->history.levels = 0;
    Srec_142(phon);
    internStarRec_PAL_free(phon->history.beams);
    phon->history.beams = 0;
    internStarRec_PAL_free(phon->history.bests);
    phon->history.bests = 0;
    internStarRec_PAL_free(phon->history.gains);
    phon->history.gains = 0;
    internStarRec_PAL_free(phon->paths.f36);
    phon->paths.f36 = 0;
    internStarRec_PAL_free(phon->paths.f40);
    phon->paths.f40 = 0;
    for (i = 0; i < phon->nlists; i++) {
        internStarRec_PAL_free(phon->paths.f8[i]);
        phon->paths.f8[i] = 0;
        internStarRec_PAL_free(phon->paths.f12[i]);
        phon->paths.f12[i] = 0;
        internStarRec_PAL_free(phon->paths.f16[i]);
        phon->paths.f16[i] = 0;
        internStarRec_PAL_free(phon->paths.f20[i]);
        phon->paths.f20[i] = 0;
        internStarRec_PAL_free(phon->paths.f24[i]);
        phon->paths.f24[i] = 0;
        internStarRec_PAL_free(phon->paths.f28[i]);
        phon->paths.f28[i] = 0;
        internStarRec_PAL_free(phon->paths.f32[i]);
        phon->paths.f32[i] = 0;
        internStarRec_PAL_free(phon->paths.f4444[i]);
        phon->paths.f4444[i] = 0;
    }
    internStarRec_PAL_free(phon->paths.f8);
    phon->paths.f8 = 0;
    internStarRec_PAL_free(phon->paths.f12);
    phon->paths.f12 = 0;
    internStarRec_PAL_free(phon->paths.f16);
    phon->paths.f16 = 0;
    internStarRec_PAL_free(phon->paths.f20);
    phon->paths.f20 = 0;
    internStarRec_PAL_free(phon->paths.f24);
    phon->paths.f24 = 0;
    internStarRec_PAL_free(phon->paths.f28);
    phon->paths.f28 = 0;
    internStarRec_PAL_free(phon->paths.f32);
    phon->paths.f32 = 0;
    internStarRec_PAL_free(phon->paths.f4444);
    phon->paths.f4444 = 0;
    internStarRec_PAL_free(phon->paths.lengths);
    phon->paths.lengths = 0;
    internStarRec_PAL_free(phon->history.f0);
    phon->history.f0 = 0;
    internStarRec_PAL_free(phon->trace.previous);
    phon->trace.previous = 0;
    internStarRec_PAL_free(phon->trace.links);
    phon->trace.links = 0;
    internStarRec_PAL_free(phon->trace.f0);
    phon->trace.f0 = 0;
    SAIPDevCBData_2375(&phon->features);
    Srec_FreeLexicon(&phon->lexicon);
    Decoder_Free(&phon->models);
    internStarRec_PAL_free(phon->f32);
    phon->f32 = 0;
    internStarRec_PAL_free(phon->f28);
    phon->f28 = 0;
    if (phon->buffer) {
        if (phon->buffer->f8) {
            for (i = 0; i < phon->buffer->nsets; i++) {
                bitarray_free(phon->buffer->sets[i].bits);
                phon->buffer->sets[i].bits = 0;
            }
            phon->buffer->nsets = 0;
        }
        if (phon->buffer->last > -1) {
            for (i = 0; i <= phon->buffer->last; i++)
                bitarray_free(phon->buffer->blocks[i].bits);
            phon->buffer->last = -1;
            phon->buffer->count = 0;
        }
        internStarRec_PAL_free(phon->buffer->blocks);
        phon->buffer->blocks = 0;
        internStarRec_PAL_free(phon->buffer->sets);
        phon->buffer->sets = 0;
        internStarRec_PAL_free(phon->buffer->scores);
        phon->buffer->scores = 0;
        internStarRec_PAL_free(phon->buffer);
        phon->buffer = 0;
    }
    internStarRec_PAL_free(*handle);
    *handle = 0;
}
