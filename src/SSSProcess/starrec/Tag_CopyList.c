/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "chart.h"

extern int chart_once __asm__("d_0817fe68");

struct Tag *Tag_CopyList(struct Chart *chart, struct Tag *tag)
{
    struct Tag *head = 0;
    struct Tag **link;
    struct Tag *item;

    if (tag == 0)
        return 0;
    link = &head;
    do {
        do {
            item = Tag_Copy(chart, tag);
            if (chart->error != 0)
                return 0;
        } while (chart_once);
        tag = tag->next;
        *link = item;
        link = &item->next;
    } while (tag != 0);
    return head;
}
