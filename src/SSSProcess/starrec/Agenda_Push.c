/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "chart.h"

struct AgendaItem {
    int f0[8];
    int f32;
};

struct AgendaChart {
    struct AgendaEntry *entries;
    int count;
    int pos;
    int size;
};

void *StarRec_PAL_memmove(void *dest, const void *src, int size);
void Agenda_Push(struct AgendaChart *chart, int score, struct AgendaItem *item, int from, int to) __asm__("FUN_081131f8");

#define AGENDA_WRAP(pos, size) \
    do { \
        if ((pos) >= (size)) \
            (pos) -= (size); \
        else if ((pos) < 0) \
            (pos) += (size); \
    } while (0)

void Agenda_Push(struct AgendaChart *chart, int score, struct AgendaItem *item, int from, int to)
{
    char text[32];
    int range;
    int n;
    int low;
    int pos;
    int mid;

    if (chart->count == chart->size) {
        struct AgendaEntry *entries = internStarRec_PAL_calloc(chart->count + 64, sizeof(struct AgendaEntry));

        if (entries != 0) {
            struct AgendaEntry *out = entries + 64;
            struct AgendaEntry *in = chart->entries + chart->pos;
            int left = chart->size - chart->pos;

            while (left-- != 0) {
                out->f4 = in->f4;
                out->f0 = in->f0;
                out->f8 = in->f8;
                out++;
                in++;
            }
            in = chart->entries;
            left = chart->pos;
            while (left-- != 0) {
                out->f4 = in->f4;
                out->f0 = in->f0;
                out->f8 = in->f8;
                in++;
                out++;
            }
            chart->size += 64;
            internStarRec_PAL_free(chart->entries);
            chart->entries = entries;
            chart->pos = 64;
        } else {
            int last = chart->pos - 1;

            AGENDA_WRAP(last, chart->size);
            if (chart->entries[last].f0 <= score)
                return;
            chart->count--;
        }
    }
    if (chart->count != 0) {
        if (chart->entries[chart->pos].f0 > score) {
            low = 0;
        } else {
            low = 0;
            n = chart->count;
            range = to - from;
            do {
                struct AgendaEntry *entry;
                int width;
                int best;
                int at;

                mid = n / 2 + low;
                at = mid + chart->pos;
                AGENDA_WRAP(at, chart->size);
                entry = chart->entries;
                width = ((int)entry[at].f8 & 255) - ((int)entry[at].f8 >> 8 & 255);
                if (score < entry[at].f0 || (score == entry[at].f0 && (range > width || item->f32 != -3))) {
                    n = mid - low;
                } else {
                    n = n + low - mid - 1;
                    low = mid + 1;
                }
            } while (n > 0);
        }
        pos = chart->pos + low;
        AGENDA_WRAP(pos, chart->size);
        if (low == 0) {
            pos = chart->pos - 1;
            AGENDA_WRAP(pos, chart->size);
            chart->pos = pos;
        } else {
            int end = chart->pos + chart->count;

            AGENDA_WRAP(end, chart->size);
            if (pos < end) {
                StarRec_PAL_memmove(chart->entries + pos + 1, chart->entries + pos,
                                    (end - pos) * sizeof(struct AgendaEntry));
            } else if (pos > end) {
                StarRec_PAL_memmove(chart->entries + 1, chart->entries, end * sizeof(struct AgendaEntry));
                StarRec_PAL_memmove(chart->entries, chart->entries + chart->size - 1,
                                    sizeof(struct AgendaEntry));
                StarRec_PAL_memmove(chart->entries + pos + 1, chart->entries + pos,
                                    (chart->size - pos - 1) * sizeof(struct AgendaEntry));
            }
        }
    } else {
        pos = chart->pos;
    }
    {
        struct AgendaEntry *entry = &chart->entries[pos];

        entry->f0 = score;
        entry->f4 = item;
        entry->f8 = (unsigned char)from << 8 | (unsigned char)to;
    }
    chart->count++;
}
