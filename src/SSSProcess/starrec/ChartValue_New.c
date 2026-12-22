/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "chart.h"

extern int chart_once __asm__("d_0817fe78");

void ChartValue_Free(struct ChartValue *value) __asm__("FUN_08113e90");
struct ChartValue *ChartValue_New(struct Chart *chart, int f32, int key, int count, int kind) __asm__("FUN_08113eec");

struct ChartValue *ChartValue_New(struct Chart *chart, int f32, int key, int count, int kind)
{
    struct ChartValue *value = mempool_calloc(chart->valuePool);

    if (value == 0) {
        CHART_FAIL(chart, chart_once);
        return 0;
    }
    value->key = key;
    value->f32 = f32;
    value->kind = kind;
    value->count = count;
    if (count == 1) {
        value->scores = &value->u.one;
    } else if (count != 0) {
        value->u.many = internStarRec_PAL_calloc(4, count);
        if (value->u.many == 0) {
            ChartValue_Free(value);
            CHART_FAIL(chart, chart_once);
            return 0;
        }
        value->scores = internStarRec_PAL_calloc(4, count);
        if (value->scores == 0) {
            ChartValue_Free(value);
            CHART_FAIL(chart, chart_once);
            return 0;
        }
    }
    return value;
}
