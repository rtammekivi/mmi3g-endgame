/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

void internStarRec_PAL_free(void *data);
void bitarray_free(struct bitarray *bits);
void *StarRec_PAL_memset(void *data, int value, unsigned int size);
void Srec_136(struct SrecPhon *phon, unsigned char *flags, int f8, int f12, int f16) __asm__("FUN_080c3b7c");
void Frames_Shift(struct SrecModels *models, int count) __asm__("FUN_0810d94c");
int Srec_ResetPhon(struct SrecPhon *phon, int nframes) __asm__("FUN_080c645c");

int Srec_ResetPhon(struct SrecPhon *phon, int nframes)
{
    int i;
    int j;
    unsigned int k;
    struct SrecState **index;
    struct SrecState **nextIndex;
    struct SrecState *states;
    struct SrecTrace *trace = &phon->trace;
    struct SrecHistory *history = &phon->history;
    struct SrecPaths *paths = &phon->paths;
    struct SrecFrames *frames = &phon->frames;
    int nnodes;

    phon->f0 = nframes;
    nnodes = phon->lexicon->tree->nnodes;
    index = phon->index;
    nextIndex = phon->nextIndex;
    for (i = 0; i < nnodes; i++) {
        index[i] = 0;
        nextIndex[i] = 0;
    }
    frames->frame = 0;
    frames->count = 0;
    frames->f8 = 0;
    frames->f12 = 0;
    frames->nstates = 1;
    frames->f20 = 0;
    frames->beam = 0;
    frames->limit = phon->version - frames->beam;
    states = phon->states;
    states->node = 0;
    states->score = 0;
    states->path = 0;
    for (j = 0; j < phon->nstates; j++) {
        history->f0[j] = 0x10000;
        history->f8[j] = 0;
        history->f4[j] = 0;
        trace->f0[j] = 0x10000;
        trace->previous[j] = 0;
        trace->links[j] = 1;
        paths->lengths[j] = 0;
        for (k = 0; k < 100; k++)
            paths->f8[j][k] = -1;
    }
    trace->f0[0] = 0;
    paths->count = 0;
    for (i = 0; i < 200; i++)
        paths->f44[i] = 0xffff;
    for (k = 0; k < 100; k++)
        paths->f844[k] = 0xffff;
    StarRec_PAL_memset(phon->history.f28, 0, phon->lexicon->tree->nodes[1].arcs + 1);
    Srec_136(phon, phon->history.f28, 1, 0, -1);
    for (j = 0; j < phon->lexicon->tree->nodes[1].arcs + 1; j++) {
        phon->history.f32[j] = phon->history.f28[j];
        phon->history.f40[j] = phon->history.f36[j];
    }
    phon->history.nphones = 0;
    for (i = 0; i < phon->lexicon->tree->nnodes; i++) {
        if (phon->lexicon->tree->nodes[i].phone > 0)
            phon->history.nphones++;
    }
    if (phon->buffer->f8) {
        for (i = 0; i < phon->buffer->nsets; i++) {
            bitarray_free(phon->buffer->sets[i].bits);
            phon->buffer->sets[i].bits = 0;
        }
        phon->buffer->f8 = 0;
        phon->buffer->nsets = 0;
        internStarRec_PAL_free(phon->buffer->sets);
        phon->buffer->sets = 0;
    }
    if (phon->buffer->last > -1) {
        for (i = 0; i <= phon->buffer->last; i++)
            bitarray_free(phon->buffer->blocks[i].bits);
        phon->buffer->last = -1;
        phon->buffer->count = 0;
        phon->buffer->f24 = 0;
        internStarRec_PAL_free(phon->buffer->blocks);
        phon->buffer->blocks = 0;
    }
    Frames_Shift(phon->models, nframes);
    phon->history.f56 = 0;
    return 0;
}
