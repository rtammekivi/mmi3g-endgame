#include "cc.h"
#include "cc_log.h"

#define ABS(x) ((x) < 0 ? -(x) : (x))

typedef struct CCTime {
    long long time;
    int delay;
    int master;
} CCTime;

extern const char s_input_processing[] __asm__("s_00079024") __attribute__((visibility("hidden")));
extern const char s_input_overrun[] __asm__("s_00079038") __attribute__((visibility("hidden")));
extern const char s_overrun_sync[] __asm__("s_00079064") __attribute__((visibility("hidden")));
extern const char s_overrun_reinit[] __asm__("s_000790b4") __attribute__((visibility("hidden")));
extern const char s_cut_equalize[] __asm__("s_000790cc") __attribute__((visibility("hidden")));
extern const char s_init_freq[] __asm__("s_00079104") __attribute__((visibility("hidden")));
extern const char s_cut_room[] __asm__("s_00079124") __attribute__((visibility("hidden")));
extern const char s_init_sync[] __asm__("s_00079150") __attribute__((visibility("hidden")));
extern const char s_reinit_ce[] __asm__("s_0007919c") __attribute__((visibility("hidden")));
extern const char s_hard_adjust[] __asm__("s_000791c8") __attribute__((visibility("hidden")));
extern const char s_adjustment[] __asm__("s_000791fc") __attribute__((visibility("hidden")));
extern const char s_adjust_freq[] __asm__("s_00079234") __attribute__((visibility("hidden")));
extern const char s_adjust_error[] __asm__("s_00079254") __attribute__((visibility("hidden")));
extern const char s_adjust_fatal[] __asm__("s_0007928c") __attribute__((visibility("hidden")));
extern int StarRec_SRC_discardFromQueue(int src, int n, int *done);
extern int StarRec_SRC_getUsedEntries(int src, int *n);
extern int StarRec_SRC_getFreeEntries(int src, int *n);
extern int StarRec_SRC_Read_setParam(int src, int id, int value);
extern int StarRec_SRC_Read_getParam(int src, int id, int *value);
extern int StarRec_SRC_Read_process(int src, void *out, int n, int *done);
extern void cc_accum(CCH *h, long long start) __asm__("FUN_00029ed8") __attribute__((visibility("hidden")));
extern int cc_max(CC *c) __asm__("FUN_00029dc0") __attribute__((visibility("hidden")));
extern void cc_restart(CC *c) __asm__("FUN_00029f54") __attribute__((visibility("hidden")));
extern void cc_sample(CCH *h, CCTime *time) __asm__("FUN_00029e30") __attribute__((visibility("hidden")));

static inline int cc_master_index(CC *c)
{
    int i;

    for (i = 0; i < c->n; i++) {
        if (c->ch[i]->w56 != 0)
            return i;
    }
    return -1;
}

int StarRec_CC_InputProcessing(CC *c, void **out, CCTime *time, int *ready, int *partial)
{
    CC_LOG_BUFFERS;
    int cut;
    int used;
    int cut2;
    int room;
    int cut3;
    int avail;
    int cur;
    int done;
    int i;
    int k;
    int j;
    CCH **ch;
    int n;
    int overrun = 0;
    int rc;

    for (i = 0; i < c->n; i++)
        ;
    CC_LOG(6, s_input_processing);
    *ready = 0;
    *partial = 0;
    ch = c->ch;
    n = c->n;
    for (i = 0; i < n; i++) {
        CCH *h = ch[i];
        int v;
        int busy;
        int again;

        do {
            v = h->t.w4;
            busy = h->b4;
            again = h->t.w4;
        } while ((v != again) | (busy != 0));
        h->w48 = v;
        if (v != h->t.w8) {
            overrun++;
            c->s.w12++;
            CC_LOG(3, s_input_overrun, i);
        }
    }
    if (overrun != 0) {
        for (i = 0; i < n; i++) {
            int max = 0;

            for (k = 0; k < 2; k++) {
                for (j = i; j < n; j++) {
                    if (j == i || ch[j]->w60 == ch[i]) {
                        CCH *h = ch[j];
                        int d = (h->w48 - h->t.w8) * h->w32;

                        if (k != 0) {
                            if (StarRec_SRC_discardFromQueue(h->src, max - d, &cut) != 0) {
                                c->s.w24++;
                                CC_LOG(2, s_overrun_sync, i);
                            }
                        } else if (d > max)
                            max = d;
                    }
                }
            }
        }
        for (i = 0; i < n; i++)
            ch[i]->t.w8 = ch[i]->w48;
        CC_LOG(3, s_overrun_reinit);
        c->w8 = 1;
    }
    if (c->w8 != 0) {
        int busy = 0;

        for (j = 0; j < n; j++) {
            if (ch[j]->t.w84 == 0)
                busy |= ch[j]->w8;
        }
        if (busy == 0) {
            int min = 0x7fffffff;
            _Bool ok = 1;
            long long now = c->clock();

            for (j = 0; j < n; j++)
                cc_accum(ch[j], now);
            for (j = 0; j < n; j++) {
                if (ch[j]->w48 < min)
                    min = ch[j]->w48;
            }
            for (j = 0; j < n; j++) {
                if (ch[j]->t.w84 == 0) {
                    if (ch[j]->w48 - ch[j]->w52 > min - 1000)
                        ok = 0;
                }
            }
            if (ok) {
                int limit = cc_max(c) + (int)(c->w16 * 1000000LL / (*c->ch)->w44) + 2000;

                if (min > limit)
                    min = limit;
                for (i = 0; i < 2; i++) {
                    for (j = n - 1; j >= 0; j--) {
                        CCH *h = ch[j];

                        if (h->t.w84 == 0) {
                            CCH *m = h;
                            int drop;

                            if (h->w60 != 0)
                                m = h->w60;
                            drop = (long long)(m->w48 - min) * m->w40 / 1000000;
                            StarRec_SRC_getUsedEntries(h->src, &used);
                            if (drop > used) {
                                i = 2;
                                j = -1;
                            }
                            if (i == 1) {
                                CC_LOG(4, s_cut_equalize, j, drop);
                                StarRec_SRC_discardFromQueue(h->src, drop, &cut2);
                            }
                        }
                    }
                    if (i == 1) {
                        for (j = 0; j < n; j++) {
                            int rate = ch[j]->w40;
                            int freq = rate;

                            ch[j]->t.w48 = rate * 100;
                            CC_LOG(4, s_init_freq, j, rate);
                            StarRec_SRC_Read_setParam(ch[j]->src, 2, freq);
                            ch[j]->t.w20 = 0;
                        }
                        cc_restart(c);
                        c->w8 = 0;
                    }
                }
            }
        }
    }
    if (c->w8 != 0) {
        int late = 0;

        for (j = 0; j < n; j++) {
            StarRec_SRC_getFreeEntries(ch[j]->src, &room);
            ch[j]->w48 = ch[j]->t.w0 - room;
            late += ch[j]->w48 > 0;
        }
        if (late != 0) {
            for (i = 0; i < n; i++) {
                if (ch[i]->w60 == 0) {
                    int max = 0;

                    for (j = i; j < n; j++) {
                        if (j == i || ch[j]->w60 == ch[i]) {
                            if (ch[j]->w48 > max)
                                max = ch[j]->w48;
                        }
                    }
                    if (max != 0) {
                        for (j = i; j < n; j++) {
                            if (j == i || ch[j]->w60 == ch[i]) {
                                CC_LOG(ch[j]->t.w84 != 0 ? 3 : 4, s_cut_room, j, max);
                                k = StarRec_SRC_discardFromQueue(ch[j]->src, max, &cut3);
                                if (k != 0) {
                                    c->s.w24++;
                                    CC_LOG(2, s_init_sync, i);
                                }
                            }
                        }
                    }
                }
            }
        }
    } else {
        _Bool all = 1;

        for (i = 0; i < n; i++) {
            StarRec_SRC_getUsedEntries(ch[i]->src, &avail);
            if (ch[i]->t.w72 == 0 && avail < ch[i]->t.w12)
                all = 0;
        }
        if (all) {
            CCH *ref = c->ch[cc_master_index(c)];

            *ready = 1;
            cc_sample(ref, time);
            time->delay = c->w44 - ref->w52;
            time->master = ref->t.w84 == 0;
            if (ref->t.w84 == 0 && c->w352 != 0 && --c->w52 == 0) {
                long long now = c->clock();
                int base;

                cc_restart(c);
                for (j = 0; j < n; j++)
                    cc_accum(ch[j], now);
                base = ref->w48;
                for (j = n - 1; j >= 0; j--) {
                    CCH *m = ch[j];

                    if (ch[j]->w60 != 0)
                        m = ch[j]->w60;
                    if (m->w56 == 0 && m->t.w84 == 0) {
                        int old;
                        int smooth;
                        int next;
                        int d = m->w48 - base;
                        int freq;
                        int span;
                        int gain;
                        int last;

                        if (d > c->w40 + 1000 || -d > c->w40 + 1000) {
                            d = m->t.w20;
                            CC_LOG(3, s_reinit_ce, j);
                            c->s.w20++;
                            c->w8 = 1;
                        }
                        StarRec_SRC_Read_getParam(m->src, 2, &cur);
                        old = cur;
                        last = m->t.w20;
                        span = c->w32;
                        gain = c->w24;
                        smooth = (long long)(old * 1000) * (d + span - last) / span;
                        ch[j]->t.w48 = smooth = (c->w56 * m->t.w48 + smooth) / (c->w56 + 10);
                        if (ABS(d) > m->t.w44) {
                            freq = (long long)smooth * (d * gain / 10 + span) / (span * 100);
                            if (ABS(freq - old) > 1) {
                                CC_LOG(4, s_hard_adjust, old, freq, j);
                            }
                        } else {
                            if (d > 0)
                                freq = (smooth + 120) / 100;
                            else
                                freq = (smooth - 20) / 100;
                            if (ABS(freq - old) > 1)
                                freq = (old + freq) / 2;
                        }
                        CC_LOG(5, s_adjustment, j, old, freq, smooth);
                        ch[j]->t.w20 = d;
                        next = freq;
                        do {
                            CC_LOG(5, s_adjust_freq, j, next);
                            rc = StarRec_SRC_Read_setParam(ch[j]->src, 2, next);
                            if (rc != 0) {
                                CC_LOG(3, s_adjust_error, j, next);
                                c->s.w32++;
                                if (next > ch[j]->w40)
                                    next--;
                                else if (next < ch[j]->w40)
                                    next++;
                                else {
                                    CC_LOG(1, s_adjust_fatal, j);
                                    c->s.w28++;
                                    rc = 0;
                                }
                            }
                        } while (rc != 0);
                    }
                }
            }
            for (i = 0; i < n; i++) {
                StarRec_SRC_Read_process(ch[i]->src, out[i], c->w16, &done);
                if (ch[i]->t.w72 != 0 && done != c->w16)
                    *partial = 1;
            }
        }
    }
    return 0;
}
