/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "chart.h"

extern int chart_once __asm__("d_0817fe68");

struct Tag *Tag_Combine(struct Chart *chart, struct Tag *tag, struct Tag *other) __asm__("FUN_08110980");
struct Tag *Tag_MergeLists(struct Chart *chart, struct Tag *list, struct Tag *other) __asm__("FUN_08110b74");

static inline struct Tag *Tag_Merge(struct Chart *chart, struct Tag *tag, struct Tag *other)
{
    if (tag->type == 6 || other->type == 6) {
        tag->type = 6;
        return tag;
    }
    switch (tag->type) {
    case 4:
        switch (other->type) {
        case 0:
        case 3:
        case 4:
            do {
                tag = Tag_Combine(chart, tag, other);
                if (chart->error != 0)
                    return 0;
            } while (chart_once);
            return tag;
        case 1:
            tag->type = 6;
            return tag;
        case 2:
            tag->type = 6;
            return tag;
        case 5:
            tag->type = 6;
            return tag;
        }
        break;
    case 5:
        switch (other->type) {
        case 0:
            tag->type = 6;
            return tag;
        case 1:
            tag->type = 6;
            return tag;
        case 2:
            tag->type = 6;
            return tag;
        case 3:
            tag->type = 6;
            return tag;
        case 4:
            tag->type = 6;
            return tag;
        case 5:
            do {
                tag->u.child = Tag_MergeLists(chart, tag->u.child, other->u.child);
                if (chart->error != 0)
                    return 0;
            } while (chart_once);
            return tag;
        }
        break;
    case 0:
    case 3:
        switch (other->type) {
        case 0:
        case 3:
        case 4:
            do {
                tag = Tag_Combine(chart, tag, other);
                if (chart->error != 0)
                    return 0;
            } while (chart_once);
            return tag;
        case 1:
            tag->type = 6;
            return tag;
        case 2:
            tag->type = 6;
            return tag;
        case 5:
            tag->type = 6;
            return tag;
        }
        break;
    case 1:
        tag->type = 6;
        return tag;
    case 2:
        tag->type = 6;
        return tag;
    }
    tag->type = 6;
    return tag;
}

struct Tag *Tag_MergeLists(struct Chart *chart, struct Tag *list, struct Tag *other)
{
    struct Tag **link;
    struct Tag *item;
    char text[32];

    while (other != 0) {
        link = &list;
        while (*link != 0 && (*link)->f4 != other->f4)
            link = &(*link)->next;
        if (*link != 0) {
            do {
                *link = Tag_Merge(chart, *link, other);
                if (chart->error != 0)
                    return 0;
            } while (chart_once);
        } else {
            do {
                item = Tag_Copy(chart, other);
                if (chart->error != 0)
                    return 0;
            } while (chart_once);
            item->next = list;
            list = item;
        }
        other = other->next;
    }
    return list;
}
