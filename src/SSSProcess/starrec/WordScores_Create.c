/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lists.h"

struct WordScores {
    void *f0;
    void *counts;
    char *data;
    int f12[2];
    void *ids;
    void *values;
};

int WordScores_Create(struct WordScores **handle) __asm__("FUN_080cbbf8");

int WordScores_Create(struct WordScores **handle)
{
    struct WordScores *scores = internStarRec_PAL_calloc(1, sizeof(struct WordScores));

    if (scores == 0)
        return 0xa810;
    scores->data = internStarRec_PAL_calloc(10, 12);
    if (scores->data == 0) {
        Voice_FreeData((struct Voice **)&scores);
        return 0xa810;
    }
    *handle = scores;
    scores->values = scores->data + 40;
    scores->counts = scores->data + 80;
    scores->ids = scores->data + 100;
    return 0;
}
