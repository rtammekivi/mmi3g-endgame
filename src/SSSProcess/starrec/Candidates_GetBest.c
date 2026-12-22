/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct Candidates {
    char r0[128];
    int num;
    short *ids;
    int f136;
    int *scores;
};

int Candidates_GetBest(struct Candidates *cands, int max, int *num, short *ids, int *scores) __asm__("FUN_080cc8ae");

int Candidates_GetBest(struct Candidates *cands, int max, int *num, short *ids, int *scores)
{
    int count = cands->num;
    short *id = cands->ids;
    int *score = cands->scores;
    int i;
    int j;
    int best;
    short bestId;
    int bestScore;

    if (max > count)
        max = count;
    for (i = 0; i < max; i++) {
        best = i;
        bestId = id[i];
        bestScore = score[i];
        for (j = i + 1; j < count; j++) {
            if (bestScore > score[j]) {
                bestId = id[j];
                bestScore = score[j];
                best = j;
            }
        }
        id[best] = id[i];
        score[best] = score[i];
        id[i] = bestId;
        ids[i] = bestId;
        score[i] = bestScore;
        scores[i] = bestScore;
    }
    *num = max;
    return 0;
}
