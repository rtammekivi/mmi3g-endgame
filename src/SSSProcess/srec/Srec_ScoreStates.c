/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

void *StarRec_PAL_memset(void *data, int value, unsigned int size);
void Srec_ScoreStates(struct SrecPhon *phon, int f48, int count, struct SrecState *states,
                      struct SrecFrames *frames) __asm__("FUN_080c6f88");

void Srec_ScoreStates(struct SrecPhon *phon, int f48, int count, struct SrecState *states, struct SrecFrames *frames)
{
    int *scores = phon->f28;
    int best;
    int bestInner;
    int limit;
    struct SrecLexicon *lexicon = phon->lexicon;
    struct SrecTreeNode *nodes = lexicon->tree->nodes;
    int i;
    int first;
    int second;
    int end;
    int *levels = phon->history.levels;
    int scale = 0;
    int extra;

    first = lexicon->tree->f16;
    second = lexicon->tree->f20;
    end = lexicon->tree->f24;
    bestInner = 0x10000;
    best = 0x10000;
    for (i = 0; i < count; i++) {
        int node = states[i].node;

        states[i].score = states[i].score + scores[nodes[node].f4];
    }
    for (i = 0; i < count; i++) {
        int score;
        int node;

        node = states[i].node;
        score = states[i].score;
        if (best > score)
            best = score;
        if (node < end && (node < first || node >= second)) {
            if (bestInner > score)
                bestInner = score;
        }
    }
    frames->f20 = best;
    frames->f24 = bestInner;
    frames->beam = -3144 - (frames->f20 < 9431 ? frames->f20 : 9431);
    if (phon->history.f52 == 1)
        limit = frames->limit = -414 - frames->beam;
    else
        limit = frames->limit = phon->version - frames->beam;
    if (phon->history.f52 == 1)
        extra = count - 500;
    else
        extra = (count - phon->history.nphones / 2 - 499) / 2;
    if (extra > 0) {
        int level;
        int total;

        StarRec_PAL_memset(levels, 0, 804);
        scale = 0;
        if (best < limit)
            scale = 0xc80000 / (best - limit);
        for (i = 0; i < count; i++) {
            if (states[i].score > limit) {
                level = 0;
            } else {
                level = (unsigned int)((states[i].score - limit) * scale) >> 16;
                if (level > 200)
                    level = 200;
            }
            levels[level]++;
        }
        level = 0;
        total = levels[0];
        if (total < extra) {
            while (total <= extra && level < 200)
                total = levels[++level] + total;
            frames->limit = limit + (level - 1) * (best - limit) / 200;
        }
    }
}
