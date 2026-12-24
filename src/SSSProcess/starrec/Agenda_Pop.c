/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "chart.h"

int Agenda_Pop(struct Chart *chart, int *a, void **b, unsigned int *c, unsigned int *d)
{
    char text[32];
    struct AgendaEntry *entry;

    if (chart->u.agenda.count == 0)
        return 0;
    entry = &chart->u.agenda.entries[chart->u.agenda.pos];
    *a = entry->f0;
    *b = entry->f4;
    *c = (entry->f8 & 0xff00) >> 8;
    *d = entry->f8 & 255;
    chart->u.agenda.count--;
    chart->u.agenda.pos++;
    if (chart->u.agenda.pos >= chart->u.agenda.size)
        chart->u.agenda.pos -= chart->u.agenda.size;
    else if (chart->u.agenda.pos < 0)
        chart->u.agenda.pos += chart->u.agenda.size;
    return 1;
}
