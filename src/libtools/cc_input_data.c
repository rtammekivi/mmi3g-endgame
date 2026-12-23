#include "cc.h"

extern int log_level __attribute__((visibility("hidden")));
extern long long (*log_clock)(void) __attribute__((visibility("hidden")));
extern const char log_format[] __attribute__((visibility("hidden")));
extern const char s_input_data[] __asm__("s_00079004") __attribute__((visibility("hidden")));
extern int StarRec_PAL_sprintf(char *s, const char *f, ...);
extern void ring_put(const char *s) __asm__("FUN_00029ae4") __attribute__((visibility("hidden")));
extern int StarRec_SRC_getFreeEntries(int src, int *n);
extern int StarRec_SRC_getUsedEntries(int src, int *n);
extern int StarRec_SRC_Read_putData(int src, const void *data, int n, int *done);

int StarRec_CC_InputData(CCH *h, const void *data, int *ready)
{
    CC *c;
    int room;
    int done;
    int used;
    int i;

    if (log_level > 5) {
        char msg[400];
        char line[500];
        long long now = log_clock();
        int sec = now / 1000000;

        StarRec_PAL_sprintf(msg, s_input_data, h);
        StarRec_PAL_sprintf(line, log_format, 6, sec, (int)(now - sec * 1000000LL), msg);
        ring_put(line);
    }
    c = h->c;
    *ready = 0;
    if (data == 0) {
        h->t.w72 = 1;
        *ready = 1;
        return 0;
    }
    h->b4 = 1;
    h->t.l52++;
    h->l20 = c->clock();
    StarRec_SRC_getFreeEntries(h->src, &room);
    if (h->w32 > room)
        h->t.w4++;
    else {
        StarRec_SRC_Read_putData(h->src, data, h->w32, &done);
        room -= h->w32;
    }
    h->b4 = 0;
    if (c->w8 != 0) {
        if (room < h->t.w0)
            *ready = 1;
        if (h->w8 != 0) {
            h->w8--;
            if (h->w8 == 0) {
                int any = 0;
                int j;

                for (j = 0; j < c->n; j++)
                    any |= c->ch[j]->w8;
                if (any == 0)
                    *ready = 1;
            }
        }
    } else {
        for (i = 0; i < c->n; i++) {
            CCH *o = c->ch[i];

            StarRec_SRC_getUsedEntries(o->src, &used);
            if (used < o->t.w12)
                return 0;
        }
        *ready = 1;
    }
    return 0;
}
