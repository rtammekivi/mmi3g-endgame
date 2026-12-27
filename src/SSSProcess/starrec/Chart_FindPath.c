/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "chart.h"

struct PathNode {
    int cost;
    int from;
    struct ChartEntry *entry;
};

struct PathEntry {
    struct PathEntry *next;
    short to;
    short from;
    short score;
    void *value;
};

struct PathChart {
    int f0[13];
    struct ChartBlock **blocks;
    int size;
    int f60[3];
    struct PathEntry **results;
    int f76[5];
    struct GrammarInfo *info;
    int f100[2];
    int error;
    int f112[5];
    struct PathNode *path;
};

extern int chart_once __asm__("d_0817fe74");

struct Tag *Chart_BuildTag(struct PathChart *chart, struct ChartEntry *entry) __asm__("FUN_08111018");
struct PathEntry *Chart_NewPathEntry(struct PathChart *chart, int from, int to) __asm__("FUN_08113de8");
void *Chart_BuildValue(struct PathChart *chart, struct Tag *tag) __asm__("FUN_08113fcc");
void Chart_FreeTags(struct PathChart *chart, struct Tag *tag) __asm__("FUN_08110a8c");
struct PathEntry *Chart_FindPath(struct PathChart *chart, unsigned short index) __asm__("FUN_08113b40");

#define CHART_TRY(chart, statement) \
    do { \
        statement; \
        if ((chart)->error != 0) \
            return 0; \
    } while (chart_once)

struct PathEntry *Chart_FindPath(struct PathChart *chart, const unsigned short index)
{
    struct PathEntry *first = 0;
    struct PathEntry **link = &first;
    struct PathNode *path;
    int i;
    int j;
    int k;

    path = chart->path = internStarRec_PAL_calloc(sizeof(struct PathNode), chart->size + 1);
    if (path == 0) {
        CHART_FAIL(chart, chart_once);
        return 0;
    }
    path[0].cost = 0;
    path[0].entry = 0;
    path[0].from = 0;
    for (i = 1; i <= chart->size; i++) {
        path[i].cost = path[i - 1].cost + 100;
        path[i].from = i - 1;
        path[i].entry = 0;
        for (j = 0; j < i; j++) {
            struct ChartBlock *block;
            int score = 1000;
            struct ChartEntry *best = 0;

            struct ChartEntry *entry;

            block = chart->blocks[(chart->size - j) * (chart->size - j + 1) / 2 + i - j];
            entry = block->entries;
            k = 0;
            for (; block != 0; block = block->next, k = 0, entry = block->entries) {
                for (; k < block->count; entry++) {
                    k++;
                    if (entry->rule == 0 && entry->score >= 0 && entry->score < score) {
                        best = entry;
                        score = entry->score;
                    }
                }
            }
            if (best != 0 && best->score + path[j].cost < path[i].cost) {
                path[i].cost = best->score + path[j].cost;
                path[i].from = j;
                path[i].entry = best;
            }
        }
    }
    for (i = chart->size; i != 0; i = path[i].from) {
        if (path[i].entry != 0 && path[i].entry->key < chart->info->f0[0]) {
            struct Tag *tag;

            CHART_TRY(chart, tag = Chart_BuildTag(chart, path[i].entry));
            CHART_TRY(chart, *link = Chart_NewPathEntry(chart, path[i].from, i));
            CHART_TRY(chart, (*link)->value = Chart_BuildValue(chart, tag));
            (*link)->score = tag->f8;
            link = &(*link)->next;
            Chart_FreeTags(chart, tag);
        }
    }
    internStarRec_PAL_free(chart->path);
    chart->path = 0;
    chart->results[index] = first;
    return first;
}
