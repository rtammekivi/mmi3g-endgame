/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "chart.h"

extern int chart_once __asm__("d_0817fe68");

struct Tag *Tag_MergeLists(struct Chart *chart, struct Tag *list, struct Tag *other) __asm__("FUN_08110b74");
struct Tag *Tag_JoinLists(struct Chart *chart, struct Tag *list, struct Tag *other) __asm__("FUN_08110dcc");

static inline struct Tag *Tag_MergeAndFree(struct Chart *chart, struct Tag *list, struct Tag *other)
{
    do {
        list = Tag_MergeLists(chart, list, other);
        if (chart->error != 0)
            return 0;
    } while (chart_once);
    Tag_FreeList(chart, other);
    return list;
}

struct Tag *Tag_JoinLists(struct Chart *chart, struct Tag *list, struct Tag *other)
{
    int from = 1000;
    int to = -1;
    struct Tag *tag = 0;
    int range;
    const int *weight;
    int score;
    int i;

    if (list == 0)
        return other;
    if (other == 0)
        return list;
    range = Tag_GetRange(list);
    if (range != 0) {
        from = range >> 8 & 0xffu;
        to = range & 0xff;
    }
    range = Tag_GetRange(other);
    if (range != 0) {
        if (from > (int)(range >> 8 & 0xffu))
            from = range >> 8 & 0xffu;
        if (to < (int)(range & 0xff))
            to = range & 0xff;
    }
    if (from != 1000 && to != -1) {
        weight = &((int *)chart->f84)[from];
        score = *weight++;
        for (i = from + 1; i < to; i++)
            score = (score * *weight++ + 500) / 1000;
        do {
            tag = Tag_New(chart, 0, 0, score);
            if (chart->error != 0)
                return 0;
        } while (chart_once);
        tag->u.range = (from << 8) | to;
    }
    Tag_RemoveEmpty(chart, &list);
    Tag_RemoveEmpty(chart, &other);
    do {
        list = Tag_MergeAndFree(chart, list, other);
        if (chart->error != 0)
            return 0;
    } while (chart_once);
    if (tag != 0) {
        tag->next = list;
        list = tag;
    }
    return list;
}
