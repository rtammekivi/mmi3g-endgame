/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "chart.h"

extern int chart_once __asm__("d_0817fe78");

struct ChartValue *ChartValue_New(struct Chart *chart, int f32, int key, int count, int kind) __asm__("FUN_08113eec");
struct ChartValue *ChartValue_FromTags(struct Chart *chart, struct Tag *tag) __asm__("FUN_08113fcc");

#define CHART_TRY(chart, call) \
    do { \
        call; \
        if ((chart)->error != 0) \
            return 0; \
    } while (chart_once)

#define VALUE_SYMBOLS(value, count) ((count) == 1 ? &(value)->u.one : (int *)(value)->u.many)

struct ChartValue *ChartValue_FromTags(struct Chart *chart, struct Tag *tag)
{
    struct ChartValue *head = 0;
    struct ChartValue **link = &head;
    int first = chart->info->firstSymbol;
    int last = first + chart->info->nsymbols;
    struct Tag *child;
    int count;
    int kind;
    int *symbols;

    while (tag != 0) {
        switch (tag->type) {
        case 4:
            kind = 3;
            count = 0;
            for (child = tag->u.child; child != 0 && kind != 0; child = child->next) {
                count += Tag_CountSymbols(child);
                switch (child->type) {
                case 3:
                    if ((int)child->u.range < first || (int)child->u.range >= last) {
                        kind = kind == 2 ? 0 : 1;
                        break;
                    }
                case 0:
                    kind = kind == 1 ? 0 : 2;
                    break;
                case 1:
                    kind = kind == 1 ? 0 : 5;
                    break;
                case 2:
                    kind = kind == 1 ? 0 : 6;
                    break;
                }
            }
            if (kind == 1 && tag->u.child->f4 == 1)
                kind = 7;
            if (kind != 0) {
                CHART_TRY(chart, *link = ChartValue_New(chart, tag->f4, kind, count, tag->f8));
                child = tag->u.child;
                symbols = VALUE_SYMBOLS(*link, count);
                for (; child != 0; child = child->next)
                    symbols = Tag_GetSymbols(chart, child, symbols);
            } else {
                CHART_TRY(chart, *link = ChartValue_New(chart, tag->f4, 0, 0, 0));
            }
            break;
        case 5:
            CHART_TRY(chart, *link = ChartValue_New(chart, tag->f4, 3, 0, tag->f8));
            CHART_TRY(chart, (*link)->child = ChartValue_FromTags(chart, tag->u.child));
            break;
        case 0:
            if (tag->f4 == 0) {
                tag = tag->next;
                continue;
            }
            count = Tag_CountSymbols(tag);
            CHART_TRY(chart, *link = ChartValue_New(chart, tag->f4, 2, count, tag->f8));
            Tag_GetSymbols(chart, tag, VALUE_SYMBOLS(*link, count));
            break;
        case 1:
            count = Tag_CountSymbols(tag);
            CHART_TRY(chart, *link = ChartValue_New(chart, tag->f4, 5, count, tag->f8));
            Tag_GetSymbols(chart, tag, VALUE_SYMBOLS(*link, count));
            break;
        case 2:
            CHART_TRY(chart, *link = ChartValue_New(chart, tag->f4, 6, 1, tag->f8));
            (*link)->u.one = tag->u.range;
            break;
        case 3:
            kind = (int)tag->u.range >= first && (int)tag->u.range < last ? 2 : 1;
            if ((kind == 1 && tag->f4 == 1) || tag->f20 == 1)
                kind = 7;
            CHART_TRY(chart, *link = ChartValue_New(chart, tag->f4, kind, 1, tag->f8));
            (*link)->u.one = tag->u.range;
            break;
        case 6:
            CHART_TRY(chart, *link = ChartValue_New(chart, tag->f4, 0, 0, 0));
            break;
        }
        link = &(*link)->next;
        tag = tag->next;
    }
    return head;
}
