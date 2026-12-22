/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "chart.h"

extern int chart_once __asm__("d_0817fe6c");

void Agenda_Init(struct Chart *chart)
{
    chart->u.agenda.size = 256;
    chart->u.agenda.entries = internStarRec_PAL_calloc(sizeof(struct AgendaEntry), chart->u.agenda.size);
    if (chart->u.agenda.entries == 0)
        CHART_FAIL(chart, chart_once);
}
