/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

struct ScoredArc {
    int f0[11];
    double scores[1];
};

int Scores_Mask(struct Scores *scores, struct ScorePair *pairs, unsigned short mask)
{
    struct ScoredArc *arc = (struct ScoredArc *)pairs;
    int i;

    for (i = 0; i < scores->count; i++) {
        if (mask & (unsigned short)(1 << i))
            arc->scores[i] = 0.0;
        else
            arc->scores[i] = -10000.0;
    }
    return 0;
}
