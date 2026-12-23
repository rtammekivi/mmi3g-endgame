/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "srec.h"

struct SrecSamples {
    int f0[3];
    int size;
    unsigned char *levels;
    short *values;
    int *f24;
};

struct SrecWords {
    int count;
    int f4[3];
    int *rules;
    int *first;
    int *last;
};

struct SrecFrameScore {
    int frame;
    int count;
    int scores[10];
    short *values;
};

void internStarRec_PAL_free(void *data);
int Srec_AlignWord(struct SrecPhon *phon, struct SrecSamples *samples, int rule, int first, int last, int *count,
                   int **durations) __asm__("FUN_080cb448");
void Features_AddPenalties(int phone, int *table, int count, short *values, int *scores) __asm__("FUN_0810d4e0");
int Srec_ForEachFrame(struct SrecFrameScore *score, struct SrecPhon *phon, struct SrecSamples *samples,
                      struct SrecWords *words, void *arg, int (*call)(void *arg, struct SrecFrameScore *score))
    __asm__("FUN_0810c554");

int Srec_ForEachFrame(struct SrecFrameScore *score, struct SrecPhon *phon, struct SrecSamples *samples,
                      struct SrecWords *words, void *arg, int (*call)(void *arg, struct SrecFrameScore *score))
{
    int nstates;
    int *durations;
    int i;
    int nwords;
    int state;
    int phone;
    int size;
    struct SrecLexicon *lexicon;
    struct SrecTreeNode *nodes;
    int frame;
    int end;
    int count;
    short *values;
    int *weights;
    int *scores;
    int j;

    lexicon = phon->lexicon;
    size = samples->size;
    nwords = words->count;
    for (i = 0; i < nwords; i++) {
        if (Srec_AlignWord(phon, samples, words->rules[i], words->first[i], words->last[i], &nstates, &durations) != 0)
            continue;
        nodes = lexicon->tree->nodes;
        frame = words->first[i] + durations[0];
        for (state = 1; state < nstates; state++) {
            phone = nodes[state].f4;
            end = frame + durations[state];
            for (; frame < end; frame++) {
                count = samples->levels[frame];
                values = samples->values + frame * size;
                weights = samples->f24 + frame * size;
                scores = score->scores;
                for (j = 0; j < count; j++)
                    scores[j] = weights[j];
                Features_AddPenalties(phone, &phon->features->f44, count, values, scores);
                score->frame = frame;
                score->count = count;
                score->values = values;
                call(arg, score);
            }
        }
        internStarRec_PAL_free(durations);
        durations = 0;
    }
    return 0;
}
