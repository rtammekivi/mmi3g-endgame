/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

void internStarRec_PAL_free(void *data);
void *internStarRec_PAL_calloc(unsigned int count, unsigned int size);
void *StarRec_PAL_memset(void *data, int value, unsigned int size);
void Srec_FreePhon(struct SrecPhon **phon) __asm__("FUN_080c5c78");
int Srec_ResizePhon(struct SrecPhon *phon, int nstates, int nframes, int f4576) __asm__("FUN_080c535c");

int Srec_ResizePhon(struct SrecPhon *phon, int nstates, int nframes, int f4576)
{
    int i;
    int old = phon->nlists;
    struct SrecTrace *lists = &phon->trace;
    int *values;

    phon->f4576 = f4576;
    phon->nframes = nframes;
    if (nstates != old) {
        phon->nlists = 0;
        internStarRec_PAL_free(phon->paths.f36);
        phon->paths.f36 = 0;
        internStarRec_PAL_free(phon->paths.f40);
        phon->paths.f40 = 0;
        for (i = 0; i < old; i++) {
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
    }
    internStarRec_PAL_free(phon->trace.previous);
    phon->trace.previous = 0;
    internStarRec_PAL_free(phon->trace.links);
    phon->trace.links = 0;
    internStarRec_PAL_free(phon->trace.f0);
    phon->trace.f0 = 0;
    lists->f0 = internStarRec_PAL_calloc(nstates * nframes, sizeof(int));
    if (!lists->f0) {
        Srec_FreePhon(&phon);
        return 0xc510;
    }
    lists->links = internStarRec_PAL_calloc(nstates * nframes, sizeof(int));
    if (!lists->links) {
        Srec_FreePhon(&phon);
        return 0xc510;
    }
    lists->previous = internStarRec_PAL_calloc(nstates * nframes, sizeof(int));
    if (!lists->previous) {
        Srec_FreePhon(&phon);
        return 0xc510;
    }
    StarRec_PAL_memset(phon->history.f36, 0, (phon->lexicon->tree->nodes[1].arcs + 1) * sizeof(int));
    if (nstates != old) {
        phon->nstates = 0;
        lists = (struct SrecTrace *)&phon->history;
        values = internStarRec_PAL_calloc(nstates, 3 * sizeof(int));
        if (!values) {
            Srec_FreePhon(&phon);
            return 0xc510;
        }
        lists->f0 = values;
        values += nstates;
        lists->links = values;
        values += nstates;
        lists->previous = values;
        phon->paths.lengths = internStarRec_PAL_calloc(nstates, sizeof(int));
        if (!phon->paths.lengths) {
            Srec_FreePhon(&phon);
            return 0xc510;
        }
        phon->paths.f8 = internStarRec_PAL_calloc(nstates, sizeof(int *));
        if (!phon->paths.f8) {
            Srec_FreePhon(&phon);
            return 0xc510;
        }
        phon->paths.f12 = internStarRec_PAL_calloc(nstates, sizeof(int *));
        if (!phon->paths.f12) {
            Srec_FreePhon(&phon);
            return 0xc510;
        }
        phon->paths.f16 = internStarRec_PAL_calloc(nstates, sizeof(int *));
        if (!phon->paths.f16) {
            Srec_FreePhon(&phon);
            return 0xc510;
        }
        phon->paths.f20 = internStarRec_PAL_calloc(nstates, sizeof(int *));
        if (!phon->paths.f20) {
            Srec_FreePhon(&phon);
            return 0xc510;
        }
        phon->paths.f24 = internStarRec_PAL_calloc(nstates, sizeof(int *));
        if (!phon->paths.f24) {
            Srec_FreePhon(&phon);
            return 0xc510;
        }
        phon->paths.f28 = internStarRec_PAL_calloc(nstates, sizeof(int *));
        if (!phon->paths.f28) {
            Srec_FreePhon(&phon);
            return 0xc510;
        }
        phon->paths.f32 = internStarRec_PAL_calloc(nstates, sizeof(int *));
        if (!phon->paths.f32) {
            Srec_FreePhon(&phon);
            return 0xc510;
        }
        phon->paths.f4444 = internStarRec_PAL_calloc(nstates, sizeof(int *));
        if (!phon->paths.f4444) {
            Srec_FreePhon(&phon);
            return 0xc510;
        }
        phon->nstates = phon->nlists = nstates;
        for (i = 0; nstates > i; i++) {
            phon->paths.f8[i] = internStarRec_PAL_calloc(100, sizeof(int));
            if (!phon->paths.f8[i]) {
                Srec_FreePhon(&phon);
                return 0xc510;
            }
            phon->paths.f12[i] = internStarRec_PAL_calloc(100, sizeof(int));
            if (!phon->paths.f12[i]) {
                Srec_FreePhon(&phon);
                return 0xc510;
            }
            phon->paths.f16[i] = internStarRec_PAL_calloc(100, sizeof(int));
            if (!phon->paths.f16[i]) {
                Srec_FreePhon(&phon);
                return 0xc510;
            }
            phon->paths.f20[i] = internStarRec_PAL_calloc(100, sizeof(int));
            if (!phon->paths.f20[i]) {
                Srec_FreePhon(&phon);
                return 0xc510;
            }
            phon->paths.f24[i] = internStarRec_PAL_calloc(100, sizeof(int));
            if (!phon->paths.f24[i]) {
                Srec_FreePhon(&phon);
                return 0xc510;
            }
            phon->paths.f28[i] = internStarRec_PAL_calloc(100, sizeof(int));
            if (!phon->paths.f28[i]) {
                Srec_FreePhon(&phon);
                return 0xc510;
            }
            phon->paths.f32[i] = internStarRec_PAL_calloc(100, sizeof(int));
            if (!phon->paths.f32[i]) {
                Srec_FreePhon(&phon);
                return 0xc510;
            }
            phon->paths.f4444[i] = internStarRec_PAL_calloc(100, sizeof(int));
            if (!phon->paths.f4444[i]) {
                Srec_FreePhon(&phon);
                return 0xc510;
            }
        }
        phon->paths.f36 = internStarRec_PAL_calloc(nstates, sizeof(int));
        if (!phon->paths.f36) {
            Srec_FreePhon(&phon);
            return 0xc510;
        }
        phon->paths.f40 = internStarRec_PAL_calloc(nstates, sizeof(int));
        if (!phon->paths.f40) {
            Srec_FreePhon(&phon);
            return 0xc510;
        }
    }
    phon->history.f56 = 0;
    return 0;
}
