/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DA_pbInfoArgs {
    void *model;
    int a;
    int b;
};

struct DataAccess {
    void *owner;
};

struct DA_pbPair {
    int key;
    int value;
};

struct DA_pbInfo {
    const char *name;
    void *model;
    int a;
    int b;
    int d;
    struct DA_pbPair pairs[8];
    int pad54;
};

extern struct DA_pbInfo DA_pbInfoTable[] __asm__("d_0839fc18");
extern struct DA_pbInfo DA_pbInfoDefault __asm__("d_083a0718");
extern const char s_matchFmt[] __asm__("s_082ddfac");

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");

int DataAccess_GetPhonebookInfo(struct DataAccess *m, struct DA_pbInfoArgs args, int d, int c, int **list,
                                int *count) __asm__("FUN_080bd3e8");

int DataAccess_GetPhonebookInfo(struct DataAccess *m, struct DA_pbInfoArgs args, int d, int c, int **list,
                                int *count)
{
    struct DA_pbInfo *best = 0;
    unsigned int bestScore = 0;
    unsigned int score;
    int value = 0;
    int v;
    int found;
    unsigned int i;
    unsigned int j;
    char buf[100];

    for (i = 0; DA_pbInfoTable[i].name[0] != 0; i++) {
        score = 0;
        v = 0;
        found = 0;
        if (DA_pbInfoTable[i].d == d && (score = 1, DA_pbInfoTable[i].model == args.model)) {
            score = 2;
            if (DA_pbInfoTable[i].a == args.a && (score = 3, DA_pbInfoTable[i].b == args.b))
                score = 4;
            for (j = 0; j < 8; j++)
                if (DA_pbInfoTable[i].pairs[j].key == c) {
                    score++;
                    found = 1;
                    v = DA_pbInfoTable[i].pairs[j].value;
                }
        }
        if (found == 1 && score != 0) if (score >= bestScore) {
            bestScore = score;
            best = &DA_pbInfoTable[i];
            value = v;
        }
    }
    if (best == 0) {
        best = &DA_pbInfoDefault;
        for (j = 0; j < 8; j++)
            if (best->pairs[j].key == c) {
                value = best->pairs[j].value;
                break;
            }
        bestScore = 3;
    }
    StarRec_PAL_sprintf(buf, s_matchFmt, best->name, bestScore);
    CDispatcher_SendInfo2Router(m->owner, buf);
    *list = (int *)best;
    *count = value;
    return 0;
}
