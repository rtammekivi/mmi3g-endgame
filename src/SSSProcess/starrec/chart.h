#ifndef STARREC_CHART_H
#define STARREC_CHART_H

struct TextNode {
    char *text;
    struct TextNode *next;
};

struct Grammar {
    int f0;
    int id;
    char *name;
    void *flags;
    int f16;
    int f20;
    int f24[2];
    int maxScore;
    int f36;
    int maxTotal;
    int f44[33];
    struct TextNode *texts;
    int f180;
    struct Grammar *next;
};

struct GrammarList {
    struct Grammar *head;
    void **names;
    int f8[3];
    int nnames;
    int count;
    int f28[33];
    int source;
    int f164;
    int nflags;
};

struct Tag {
    struct Tag *next;
    int f4;
    int f8;
    unsigned int type;
    int f16;
    int f20;
    union {
        struct Tag *child;
        unsigned int range;
    } u;
};

struct ChartEntry {
    int *rule;
    int f4;
    int key;
    int f12[3];
    int f24;
    int f28;
    int score;
};

struct ChartBlock {
    struct ChartBlock *next;
    int f4;
    int count;
    struct ChartEntry entries[8];
};

struct AgendaEntry {
    int f0;
    void *f4;
    unsigned int f8;
};

struct ChartValue {
    struct ChartValue *next;
    struct ChartValue *child;
    int f8;
    int *scores;
    short kind;
    int key;
    short count;
    int f28;
    int f32;
    union {
        int one;
        void *many;
    } u;
};

struct ScoreEntry {
    int f0;
    short from;
    short to;
    short score;
};

struct GrammarInfo {
    int f0[4];
    int nsymbols;
    int f20[5];
    int firstSymbol;
    int lastSymbol;
    int emptySymbol;
    int f52[2];
    const unsigned int *actions;
};

struct Chart {
    union {
        struct {
            struct AgendaEntry *entries;
            int count;
            int pos;
            int size;
        } agenda;
        struct {
            int f0[4];
            int *left;
            int total;
            int size;
        } score;
    } u;
    int iterPos;
    struct ChartBlock *iterBlock;
    int iterKey;
    int bestPos;
    struct ChartBlock *bestBlock;
    int bestKey;
    struct ChartBlock **blocks;
    int size;
    int f60;
    void *symbols;
    short nresults;
    void **results;
    int f76;
    int *symbolIds;
    int f84;
    int f88;
    int f92;
    struct GrammarInfo *info;
    void *used;
    void *active;
    int error;
    int f112;
    void *tagPool;
    void *blockPool;
    void *valuePool;
    void *scorePool;
    int f132;
    int f136[4];
};

#define CHART_FAIL(chart, once) \
    do { \
        if ((chart)->error == 0) \
            (chart)->error = 1; \
    } while (once)

void bitarray_set(void *bits, int index);
int bitarray_tst(void *bits, int index);
void bitarray_free(void *bits);
void bitarray_clearall(void *bits);
void *bitarray_new(int size);
void *mempool_calloc(void *pool);
void *mempool_newpool(int size, int count, int grow, const char *name);
void mempool_free(void *pool, void *p);
void *internStarRec_PAL_calloc(int count, int size);
void internStarRec_PAL_free(void *p);
int StarRec_PAL_strlen(const char *s);
char *StarRec_PAL_strcpy(char *dest, const char *src);

void TextNode_FreeList(struct TextNode **list) __asm__("FUN_08110188");
int Grammar_Add(struct GrammarList *list, int source) __asm__("FUN_081100f8");
int Grammar_RemoveFirst(struct GrammarList *list) __asm__("FUN_081101c8");
int Grammar_Finish(struct GrammarList *list) __asm__("FUN_08110210");
void GrammarList_Free(struct GrammarList **list) __asm__("FUN_081102a8");
int Grammar_Enable(struct Grammar *grammar, struct Grammar *base, int id, unsigned int mask) __asm__("FUN_0811041c");
unsigned int Tag_GetRange(struct Tag *tag) __asm__("FUN_081108a8");
struct Tag *Tag_New(struct Chart *chart, int type, int f4, int f8) __asm__("FUN_08110924");
void Tag_FreeList(struct Chart *chart, struct Tag *tag) __asm__("FUN_08110a8c");
struct Tag *Tag_Copy(struct Chart *chart, struct Tag *tag) __asm__("FUN_08110ad8");
struct Tag *Tag_CopyList(struct Chart *chart, struct Tag *tag) __asm__("FUN_08110d28");
void Tag_RemoveEmpty(struct Chart *chart, struct Tag **link) __asm__("FUN_08110d8c");
void Agenda_Init(struct Chart *chart) __asm__("FUN_08113174");
void Agenda_Reset(struct Chart *chart) __asm__("FUN_081131e0");
int Agenda_Pop(struct Chart *chart, int *a, void **b, unsigned int *c, unsigned int *d) __asm__("FUN_08113438");
int Chart_GetRest(struct Chart *chart, int from, int to, int score) __asm__("FUN_08113690");
void Chart_Init(struct Chart *chart, int size) __asm__("FUN_081136cc");
struct ChartEntry *Chart_AddEntry(struct Chart *chart, int from, int to) __asm__("FUN_0811378c");
void Chart_StartIter(struct Chart *chart, int from, int to, int key) __asm__("FUN_0811383c");
struct ChartEntry *Chart_NextEntry(struct Chart *chart) __asm__("FUN_08113880");
void Chart_StartBest(struct Chart *chart, int from, int to, int key) __asm__("FUN_081138e4");
struct ChartEntry *Chart_NextBest(struct Chart *chart) __asm__("FUN_08113928");
struct ChartEntry *Chart_Find(struct Chart *chart, int from, int to, int f4, int *rule, int f24, int f28) __asm__("FUN_08113990");
int Tag_CountSymbols(struct Tag *tag) __asm__("FUN_08113d54");
int *Tag_GetSymbols(struct Chart *chart, struct Tag *tag, int *symbols) __asm__("FUN_08113d7c");
void Chart_InitSymbols(struct Chart *chart) __asm__("FUN_081143d0");
void Words_Copy(const int *src, int *dest, int count) __asm__("FUN_0811443c");

void Search_Free(struct Chart *chart) __asm__("FUN_0810f81c");

#endif
