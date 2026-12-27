/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

void Decoder_ResetHyps(struct SrecModels *models) __asm__("FUN_0810df00");
struct SrecState *Srec_137(struct SrecPhon *phon, struct SrecState *next, int path, int score, unsigned char *f32,
                           int *f40) __asm__("FUN_080c3cb8");
struct SrecState *Srec_138(struct SrecPhon *phon, struct SrecState *next, int frame) __asm__("FUN_080c3fa8");
void Srec_EnterSilence(struct SrecPhon *phon, int score, int path, struct SrecNode *nodes,
                       int node) __asm__("FUN_080c3188");
void Srec_EnterPhone(struct SrecPhon *phon, int score, int path, struct SrecNode *nodes,
                     int node) __asm__("FUN_080c1a8c");
void Scores_Accumulate(int *to, int *from, int frame) __asm__("FUN_0810d5ac");
void Srec_ScoreStates(struct SrecPhon *phon, int f48, int count, struct SrecState *states,
                      struct SrecFrames *frames) __asm__("FUN_080c6f88");
void Srec_AdvanceFrame(struct SrecPhon *phon, int frame) __asm__("FUN_080c6880");

void Srec_AdvanceFrame(struct SrecPhon *phon, int input)
{
    int j;
    int i;
    int count;
    int f48;
    struct SrecState *state;
    struct SrecState *states = phon->states;
    struct SrecState *next = phon->next;
    struct SrecFrames *frames = &phon->frames;
    struct SrecLexicon *lexicon = phon->lexicon;
    int nnodes = lexicon->tree->nnodes;
    struct SrecTreeNode *nodes = lexicon->tree->nodes;
    struct SrecNode *list = lexicon->net->nodes;
    struct SrecModels *models = phon->models;
    int nstates = frames->nstates;
    int best;
    struct SrecHistory *history = &phon->history;
    int beam = frames->beam;
    int limit = frames->limit;

    if (phon->f0 <= 0)
        return;
    phon->history.f56 = 0;
    phon->history.beams[frames->frame] = beam;
    Decoder_ResetHyps(models);
    count = 0;
    state = states;
    best = state->score;
    if (best > limit)
        best = 0x10000;
    else
        best += beam;
    phon->index[state->node] = 0;
    next = Srec_137(phon, next, state->path, best, phon->history.f32, phon->history.f40);
    state++;
    for (i = 0; i < nstates - 1; i++, state++) {
        int base;
        int phone;
        int to;
        int score;
        struct SrecState *target;
        struct SrecTreeNode *node;
        struct SrecState **index = phon->nextIndex;
        int from = state->node;
        struct SrecArc *arc;
        int narcs;

        phon->index[from] = 0;
        base = state->score;
        if (base >= limit)
            continue;
        base += beam;
        node = &nodes[from];
        phone = node->phone;
        if (phone > 0) {
            phone--;
            if (lexicon->classes[models->models[list[phone].phone].id] == 10)
                Srec_EnterSilence(phon, base, state->path, list, phone);
            else
                Srec_EnterPhone(phon, base, state->path, list, phone);
        }
        to = from;
        score = node->loop + base;
        target = index[to];
        if (!target) {
            index[to] = next;
            next->node = to;
            next->score = score;
            next->path = state->path;
            next++;
        } else if (target->score > score) {
            target->score = score;
            target->path = state->path;
        }
        to++;
        if (to >= nnodes)
            continue;
        if ((score = node->skip) != 4095) {
            score += base;
            target = index[to];
            if (!target) {
                index[to] = next;
                next->node = to;
                next->score = score;
                next->path = state->path;
                next++;
            } else if (target->score > score) {
                target->score = score;
                target->path = state->path;
            }
        }
        arc = &lexicon->tree->arcs[j = node->arcs];
        narcs = node[1].arcs - j;
        for (j = 0; j < narcs; j++, arc++) {
            to = arc->to;
            score = arc->score + base;
            target = index[to];
            if (!target) {
                index[to] = next;
                next->node = to;
                next->score = score;
                next->path = state->path;
                next++;
            } else if (target->score > score) {
                target->score = score;
                target->path = state->path;
            }
        }
    }
    if (*history->f0 <= 0xffff) {
        frames->count = frames->frame;
        next = Srec_138(phon, next, frames->frame);
    }
    count = next - phon->next;
    next = phon->next;
    phon->history.bests[frames->frame] = phon->next->score;
    f48 = phon->features->f48;
    Scores_Accumulate(phon->f28, &phon->features->f44, input);
    Srec_ScoreStates(phon, f48, count, next, frames);
    phon->history.gains[frames->frame] = phon->next->score - phon->history.bests[frames->frame];
    frames->nstates = count;
    states = phon->states;
    phon->states = phon->next;
    phon->next = states;
    {
        struct SrecState **index = phon->index;

        phon->index = phon->nextIndex;
        phon->nextIndex = index;
    }
    frames->frame++;
    if (!frames->f8) {
        frames->f12 = (frames->f12 * 9 + (frames->f24 - frames->f20)) / 10;
        if (frames->f12 > 2730)
            frames->f8++;
    }
}
