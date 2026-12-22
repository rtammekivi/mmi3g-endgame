/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "chart.h"

extern int chart_once __asm__("d_0817fe68");

struct Tag *Tag_Combine(struct Chart *chart, struct Tag *tag, struct Tag *other) __asm__("FUN_08110980");

struct Tag *Tag_Combine(struct Chart *chart, struct Tag *tag, struct Tag *other)
{
    struct Tag *item;
    struct Tag **link;

    if (tag->type == 0 || tag->type == 3) {
        do {
            item = Tag_New(chart, tag->type, tag->f4, tag->f8);
            if (chart->error != 0)
                return 0;
        } while (chart_once);
        item->u.child = tag->u.child;
        tag->u.child = item;
        tag->type = 4;
    }
    link = &tag->u.child;
    while (*link != 0)
        link = &(*link)->next;
    if (other->type == 0 || other->type == 3) {
        do {
            item = Tag_New(chart, other->type, other->f4, other->f8);
            if (chart->error != 0)
                return 0;
        } while (chart_once);
        item->u.child = other->u.child;
        other->u.child = item;
        other->type = 4;
    }
    tag->f8 = tag->f8 * other->f8 / 1000;
    other = other->u.child;
    while (other != 0) {
        do {
            item = *link = Tag_New(chart, other->type, other->f4, other->f8);
            if (chart->error != 0)
                return 0;
        } while (chart_once);
        item->u.child = other->u.child;
        other = other->next;
        link = &(*link)->next;
    }
    return tag;
}
