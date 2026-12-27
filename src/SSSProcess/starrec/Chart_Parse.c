/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "chart.h"

#define SYMBOL_KIND(symbol) ((symbol) & 0xf00000)
#define SYMBOL_OPTIONAL 0x100000

#define CHART_TRY(chart, call, result) \
    do { \
        call; \
        if ((chart)->error != 0) \
            return result; \
    } while (chartRetry)

struct Word {
    int from;
    int to;
    int symbol;
    int f12[3];
    int score;
};

struct WordList {
    int count;
    int size;
    struct Word *words;
};

struct ParseEntry {
    unsigned int *symbol;
    void *rule;
    int key;
    int f12[3];
    struct ParseEntry *left;
    struct ParseEntry *right;
    int score;
};

struct ParseResult {
    struct ParseResult *next;
    short from;
    short to;
    short score;
    struct ChartValue *values;
    short complete;
};

extern int chartRetry __asm__("d_0817fe64");

void *internStarRec_PAL_realloc(void *p, int size);
void Chart_StartPhase(struct Chart *chart) __asm__("FUN_0810f76c");
void Chart_EndPhase(struct Chart *chart) __asm__("FUN_08110f44");
void Chart_InitScores(struct Chart *chart, struct WordList *words) __asm__("FUN_081134c0");
void Chart_ClearScores(struct Chart *chart) __asm__("FUN_08113a58");
void Chart_SetSymbols(struct Chart *chart, struct WordList *words) __asm__("FUN_0811436c");
void Chart_PredictRules(struct Chart *chart, int from, int to, struct ParseEntry *left) __asm__("FUN_0810f638");
void Chart_AddRule(struct Chart *chart, int from, int to, void *rule, unsigned int *symbol, struct ParseEntry *left,
                   struct ParseEntry *right, int score) __asm__("FUN_0810f2d4");
void TagTable_Init(struct Chart *chart, int size) __asm__("FUN_08110f94");
struct ParseEntry *Chart_NewEntry(struct Chart *chart, int from, int to) __asm__("FUN_0811378c");
struct ParseEntry *Chart_NextBestEntry(struct Chart *chart) __asm__("FUN_08113928");
struct ParseEntry *Chart_NextIterEntry(struct Chart *chart) __asm__("FUN_08113880");
struct Tag *Tag_Build(struct Chart *chart, struct ParseEntry *entry) __asm__("FUN_08111018");
struct ParseResult *Chart_NewScore(struct Chart *chart, int from, int to) __asm__("FUN_08113de8");
struct ChartValue *ChartValue_FromTags(struct Chart *chart, struct Tag *tag) __asm__("FUN_08113fcc");
struct ParseResult *Chart_BestPartial(struct Chart *chart, int index) __asm__("FUN_08113b40");
struct ParseResult *Chart_Parse(struct Chart *chart, struct WordList *words, unsigned short index) __asm__("FUN_0810f96c");

static inline void Chart_AddWords(struct Chart *chart, struct WordList *words)
{
    int i;
    struct ParseEntry *entry;

    for (i = 0; i < words->count; i++) {
        CHART_TRY(chart, entry = Chart_NewEntry(chart, words->words[i].from, words->words[i].to), );
        entry->score = words->words[i].score;
        entry->left = 0;
        entry->right = 0;
        entry->symbol = 0;
        entry->rule = 0;
        entry->key = words->words[i].symbol;
        entry->f12[0] = words->words[i].f12[0];
        entry->f12[1] = words->words[i].f12[1];
        entry->f12[2] = words->words[i].f12[2];
        if (words->words[i].symbol != chart->info->emptySymbol)
            CHART_TRY(chart, Chart_PredictRules(chart, words->words[i].from, words->words[i].to, entry), );
    }
}

static inline int Chart_RunAgenda(struct Chart *chart)
{
    int found = 0;
    int priority;
    struct ParseEntry *entry;
    unsigned int from;
    unsigned int to;
    struct ParseEntry *other;
    int start;
    int end;

    while (Agenda_Pop(chart, &priority, (void **)&entry, &from, &to) != 0) {
        entry->score = (entry->left != 0 ? entry->left->score : 0) + (entry->right != 0 ? entry->right->score : 0);
        if (entry->symbol != 0) {
            for (end = to; end <= chart->size; end++) {
                Chart_StartBest(chart, to, end, *entry->symbol);
                while (1) {
                    other = Chart_NextBestEntry(chart);
                    if (other == 0)
                        break;
                    if (other->key == chart->info->emptySymbol) {
                        CHART_TRY(chart, Chart_AddRule(chart, from, end, entry->rule, entry->symbol, entry, other, -2), 0);
                    } else {
                        CHART_TRY(chart, Chart_AddRule(chart, from, end, entry->rule, entry->symbol + 1, entry, other, -2),
                                  0);
                        if (SYMBOL_KIND(*entry->symbol) == SYMBOL_OPTIONAL)
                            CHART_TRY(chart, Chart_AddRule(chart, from, end, entry->rule, entry->symbol, entry, other, -2),
                                      0);
                    }
                }
            }
        } else {
            if (to == chart->size && entry->key < chart->info->f0[0] && bitarray_tst(chart->active, entry->key) != 0) {
                if (from == 0) {
                    if (chart->f112 == 0) {
                        chart->f60 = (int)entry;
                        return 1;
                    }
                    found = 1;
                }
                for (start = 0; start < (int)from; start++) {
                    Chart_StartBest(chart, start, from, chart->info->emptySymbol);
                    while (1) {
                        other = Chart_NextBestEntry(chart);
                        if (other == 0)
                            break;
                        CHART_TRY(chart, Chart_AddRule(chart, start, to, entry->rule, 0, other, entry, -2), 0);
                    }
                }
            }
            for (end = to; end <= chart->size; end++) {
                Chart_StartBest(chart, to, end, chart->info->emptySymbol);
                while (1) {
                    other = Chart_NextBestEntry(chart);
                    if (other == 0)
                        break;
                    CHART_TRY(chart, Chart_AddRule(chart, from, end, entry->rule, 0, entry, other, -2), 0);
                }
            }
            for (start = 0; start <= (int)from; start++) {
                Chart_StartIter(chart, start, from, entry->key);
                while (1) {
                    other = Chart_NextIterEntry(chart);
                    if (other == 0)
                        break;
                    CHART_TRY(chart, Chart_AddRule(chart, start, to, other->rule, other->symbol + 1, other, entry, -2), 0);
                    if (SYMBOL_KIND(*other->symbol) == SYMBOL_OPTIONAL)
                        CHART_TRY(chart, Chart_AddRule(chart, start, to, other->rule, other->symbol, other, entry, -2), 0);
                }
            }
            CHART_TRY(chart, Chart_PredictRules(chart, from, to, entry), 0);
        }
    }
    if (found)
        return 1;
    return 0;
}

struct ParseResult *Chart_Parse(struct Chart *chart, struct WordList *words, const unsigned short index)
{
    char text[32];
    struct ParseResult *head;
    struct Tag *tag = 0;
    struct ParseResult **link = &head;
    void **results;
    unsigned short n;
    int found;
    struct ChartBlock *block;
    struct ParseEntry *entry;
    int i;

    head = 0;
    if ((unsigned short)chart->nresults <= index) {
        results = internStarRec_PAL_realloc(chart->results, (index + 1) * sizeof *results);
        if (results == 0) {
            chart->error = 1;
            return 0;
        }
        for (n = chart->nresults; n <= index; n++)
            results[n] = 0;
        chart->nresults = index + 1;
        chart->results = results;
    }
    head = chart->results[index];
    if (head != 0)
        return head;
    Chart_StartPhase(chart);
    Agenda_Reset(chart);
    CHART_TRY(chart, Chart_Init(chart, words->size), 0);
    CHART_TRY(chart, Chart_InitScores(chart, words), 0);
    CHART_TRY(chart, TagTable_Init(chart, words->size), 0);
    CHART_TRY(chart, Chart_SetSymbols(chart, words), 0);
    CHART_TRY(chart, Chart_AddWords(chart, words), 0);
    CHART_TRY(chart, found = Chart_RunAgenda(chart), 0);
    if (found == 1) {
        if (chart->f112 == 0) {
            CHART_TRY(chart, tag = Tag_Build(chart, (struct ParseEntry *)chart->f60), 0);
            CHART_TRY(chart, *link = Chart_NewScore(chart, 0, chart->size), 0);
            CHART_TRY(chart, (*link)->values = ChartValue_FromTags(chart, tag), 0);
            CHART_TRY(chart, (*link)->complete = 1, 0);
            Chart_EndPhase(chart);
        } else {
            block = chart->blocks[chart->size * (chart->size + 1) / 2 + chart->size];
            Chart_EndPhase(chart);
            for (; block != 0; block = block->next) {
                for (i = 0; i < block->count; i++) {
                    entry = (struct ParseEntry *)&block->entries[i];
                    if (entry->key < chart->info->f0[0] && bitarray_tst(chart->active, entry->key) != 0 &&
                        entry->symbol == 0) {
                        CHART_TRY(chart, TagTable_Init(chart, chart->size), 0);
                        CHART_TRY(chart, tag = Tag_Build(chart, entry), 0);
                        CHART_TRY(chart, *link = Chart_NewScore(chart, 0, chart->size), 0);
                        CHART_TRY(chart, (*link)->values = ChartValue_FromTags(chart, tag), 0);
                        CHART_TRY(chart, (*link)->complete = 1, 0);
                        Chart_EndPhase(chart);
                        link = &(*link)->next;
                    }
                }
            }
        }
        chart->results[index] = head;
    } else {
        Chart_ClearScores(chart);
        CHART_TRY(chart, head = Chart_BestPartial(chart, index), 0);
        Chart_EndPhase(chart);
    }
    return head;
}
