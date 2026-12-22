/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "chart.h"

extern int chart_once __asm__("d_0817fe68");

struct Tag *Tag_Copy(struct Chart *chart, struct Tag *tag)
{
    struct Tag *copy;
    struct Tag *child;
    struct Tag *item;
    struct Tag **link;

    if (tag == 0)
        return 0;
    do {
        copy = Tag_New(chart, tag->type, tag->f4, tag->f8);
        if (chart->error != 0)
            return 0;
    } while (chart_once);
    copy->f20 = tag->f20;
    if (tag->type == 4 || tag->type == 5) {
        child = tag->u.child;
        copy->u.child = 0;
        link = &copy->u.child;
        while (child != 0) {
            do {
                item = Tag_Copy(chart, child);
                if (chart->error != 0)
                    return 0;
            } while (chart_once);
            child = child->next;
            *link = item;
            link = &item->next;
        }
    } else
        copy->u.child = tag->u.child;
    return copy;
}
