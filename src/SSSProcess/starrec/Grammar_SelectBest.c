/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
struct GrammarAlt {
    void *value;
    struct GrammarAlt *next;
};

struct GrammarNode {
    int f0[2];
    void *best;
    int f12[3];
    int count;
    int first;
    int f32[36];
    struct GrammarAlt *alts;
    int f180;
    struct GrammarNode *next;
};

struct GrammarScores {
    struct GrammarNode *nodes;
    int **scores;
    int f8[4];
    int total;
};

int Grammar_SelectBest(struct GrammarScores *ctx, int n, int *ids) __asm__("FUN_08110470");

int Grammar_SelectBest(struct GrammarScores *ctx, int n, int *ids)
{
    int ret = 0;
    int i;
    int j;
    int k;

    for (i = 0; i < n; i++) {
        struct GrammarNode *node = ctx->nodes;
        struct GrammarAlt *alt;
        int best;

        for (j = 0; j < ctx->total - ids[i] - 1; j++)
            node = node->next;
        best = 0x7fffffff;
        alt = node->alts;
        for (j = node->first; j < node->first + node->count; j++, alt = alt->next) {
            int sum = 0;

            for (k = 0; k < n; k++)
                sum += ctx->scores[ids[k]][j];
            if (sum < best) {
                best = sum;
                node->best = alt->value;
            }
        }
    }
    return ret;
}
