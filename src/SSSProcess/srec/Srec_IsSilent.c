/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

int Srec_130(int link, struct SrecPhon *phon) __asm__("FUN_080c1610");
int bitarray_tst(struct bitarray *bits, unsigned int index);
int DecoderNet_HasArc(struct SrecModels *models, int from, int to) __asm__("FUN_0810dbc8");
int Srec_IsSilent(struct SrecPhon *phon) __asm__("FUN_080c73c8");

int Srec_IsSilent(struct SrecPhon *phon)
{
    struct SrecLexicon *lexicon = phon->lexicon;
    struct SrecModels *models = phon->models;
    unsigned char *classes = lexicon->classes;
    struct SrecModel *model = models->models;
    int nstates = phon->nstates;
    int pos;
    int phone;
    int link;
    int id;
    int class;
    int i;
    struct SrecTrace *trace = &phon->trace;
    struct SrecFrames *frames = &phon->frames;
    struct SrecNodeSet *sets = phon->buffer->sets;
    struct SrecNode *nodes = lexicon->net->nodes;
    int next;
    int node;
    struct bitarray *bits;
    unsigned int bit = 0;

    if (frames->count <= 0)
        return 0;
    for (i = 0; i < nstates; i++) {
        pos = frames->count * nstates + i;
        link = trace->links[pos];
        phone = link;
        if (phone < 0) {
            node = Srec_130(link, phon);
            phone = nodes[node].phone;
        } else if (phone > 1) {
            phone = nodes[phone - 2].phone;
        }
        if (!phone)
            return 0;
        id = model[phone].id;
        class = id >= 0 ? classes[id] : 4;
        while (id >= 0 && class <= 1) {
            pos = trace->previous[pos];
            link = trace->links[pos];
            phone = link;
            if (phone < 0) {
                node = Srec_130(link, phon);
                phone = nodes[node].phone;
            } else if (phone > 1) {
                phone = nodes[phone - 2].phone;
            }
            id = model[phone].id;
            class = id >= 0 ? classes[id] : 4;
        }
        if (link < 0) {
            next = sets[-link - 1].first;
            bits = sets[-link - 1].bits;
            while (next >= 0 && bits->size > bit) {
                if (!bitarray_tst(bits, bit)) {
                    bit++;
                    next = nodes[next].next;
                } else {
                    bit++;
                    phone = nodes[next].phone;
                    next = nodes[next].next;
                    id = model[phone].id;
                    class = next >= 0 ? classes[id] : 4;
                    if (DecoderNet_HasArc(models, phone, 0))
                        return 1;
                }
            }
        } else {
            if (link > 1)
                phone = nodes[link - 2].phone;
            if (DecoderNet_HasArc(models, phone, 0))
                return 1;
        }
    }
    return 0;
}
