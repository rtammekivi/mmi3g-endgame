/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

int bitarray_tst(void *bits, unsigned int bit);
int Srec_GetTripleScore(void *models, int phone, int state, int right, int f16, int f20,
                        int f24) __asm__("FUN_0810dc48");
int Srec_GetBestScore(struct SrecPhon *phon, int index, int state) __asm__("FUN_080c7768");

int Srec_GetBestScore(struct SrecPhon *phon, int index, int state)
{
    struct SrecNodeSet *set = &phon->buffer->sets[-index - 1];
    struct SrecNode *nodes = phon->lexicon->net->nodes;
    struct SrecModel *models = phon->models->models;
    unsigned char *classes = phon->lexicon->classes;
    int node;
    int phone;
    int model;
    int right;
    struct bitarray *bits = set->bits;
    int best = 4095;
    int score;
    unsigned int bit = 0;

    for (node = set->first; node >= 0 && bit < bits->size;) {
        if (!bitarray_tst(bits, bit)) {
            bit++;
            node = nodes[node].next;
        } else {
            bit++;
            phone = nodes[node].phone;
            node = nodes[node].next;
            model = models[phone].id;
            right = node >= 0 ? classes[model] : 4;
            score = Srec_GetTripleScore(phon->models, phone, state, right, 4, -1, -1);
            best = best < score ? best : score;
        }
    }
    return best;
}
