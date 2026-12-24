#include "cc.h"
#include "cc_log.h"

#define ABS(x) ((x) < 0 ? -(x) : (x))

typedef struct CCTime {
    long long time;
    int delay;
    int master;
} CCTime;

extern const char s_processing[] __asm__("s_000792e4") __attribute__((visibility("hidden")));
extern const char s_cut_short[] __asm__("s_00079300") __attribute__((visibility("hidden")));
extern const char s_init_done[] __asm__("s_00079368") __attribute__((visibility("hidden")));
extern const char s_sync_fatal[] __asm__("s_00079388") __attribute__((visibility("hidden")));
extern const char s_overrun[] __asm__("s_000793b0") __attribute__((visibility("hidden")));
extern const char s_correction[] __asm__("s_000793dc") __attribute__((visibility("hidden")));
extern const char s_underrun[] __asm__("s_00079414") __attribute__((visibility("hidden")));
extern const char s_excessive_ce[] __asm__("s_00079444") __attribute__((visibility("hidden")));
extern const char s_init_freq[] __asm__("s_00079478") __attribute__((visibility("hidden")));
extern const char s_hard_adjust[] __asm__("s_00079494") __attribute__((visibility("hidden")));
extern const char s_adjustment[] __asm__("s_000794c8") __attribute__((visibility("hidden")));
extern const char s_reference[] __asm__("s_0007951c") __attribute__((visibility("hidden")));
extern const char s_queue_fill[] __asm__("s_0007955c") __attribute__((visibility("hidden")));
extern const char s_queue_lowest[] __asm__("s_00079594") __attribute__((visibility("hidden")));
extern int StarRec_SRC_discardFromQueue(int src, int n, int *done);
extern int StarRec_SRC_getUsedEntries(int src, int *n);
extern int StarRec_SRC_getFreeEntries(int src, int *n);
extern int StarRec_SRC_Write_setParam(int src, int id, int value);
extern int StarRec_SRC_Write_getParam(int src, int id, int *value);
extern int StarRec_SRC_Write_process(int src, const short *in, int n, int *done);
extern void cc_restart(CC *c) __asm__("FUN_00029f54") __attribute__((visibility("hidden")));
extern void cc_time(CCH *h, CCTime *time) __asm__("FUN_00029fac") __attribute__((visibility("hidden")));

int StarRec_CC_OutputProcessing(CCH *h, const short *in, CCTime *time, int *done, int last)
{
    CC_LOG_BUFFERS;
    int used;
    int cut;
    int avail;
    int cur;
    int wrote;
    CCH **ch;
    int i;
    int j;
    int n;
    int under;
    CC *c;
    int pause;
    _Bool all;
    int force;

    pause = time == 0 || time->master == 0;
    all = !(last || pause);
    CC_LOG(6, s_processing, h);
    c = h->c;
    n = c->n;
    ch = c->ch;
    *done = 0;
    force = c->w356;
    if (in != 0)
        h->t.w16 = (h->t.w16 + c->w16) & 0xffffff;
    if (pause && c->w8 != 0) {
        for (i = 0; i < n; i++)
            ch[i]->t.w28 = ch[i]->w16;
        c->w8 = 0;
    }
    for (i = 0; i < n; i++) {
        if (h != ch[i]) {
            int a = h->t.w16;
            int b = ch[i]->t.w16;

            if (a > b ? a - b >= 0x800000 : b - a <= 0x800000)
                all = 0;
        }
        if (ch[i]->t.w72 != 0)
            all = 0;
    }
    if (last != 0 && c->w8 != 0) {
        StarRec_SRC_getUsedEntries(h->src, &used);
        StarRec_SRC_discardFromQueue(h->src, used, &used);
        h->t.l64 += used;
    }
    if (c->w8 != 0 && all) {
        _Bool ok = 1;

        for (i = 0; i < n; i++) {
            if (ch[i]->w8 != 0)
                ok = 0;
        }
        if (ok) {
            _Bool full = 1;

            for (i = 0; i < n; i++) {
                if (ch[i]->w60 == 0) {
                    cc_time(ch[i], time);
                    if (ch[i]->w48 < c->w44)
                        full = 0;
                }
            }
            if (full) {
                for (i = 0; i < n; i++) {
                    CCH *o = ch[i];
                    CCH *m = o->w60 == 0 ? o : o->w60;
                    int want = (long long)(m->w48 - c->w44) * m->w40 / 1000000;
                    int miss = 0;

                    StarRec_SRC_getUsedEntries(ch[i]->src, &used);
                    if (used < want) {
                        miss = want - used;
                        want = used;
                        CC_LOG(3, s_cut_short, i);
                        c->s.w20++;
                    }
                    StarRec_SRC_discardFromQueue(ch[i]->src, want, &cut);
                    ch[i]->t.l64 += cut;
                    ch[i]->t.w28 = m->t.w32 + miss;
                }
                cc_restart(c);
                CC_LOG(4, s_init_done);
                c->w8 = 0;
            }
        }
        if (c->w8 != 0) {
            for (i = 0; i < n; i++) {
                StarRec_SRC_getFreeEntries(ch[i]->src, &avail);
                if (avail < ch[i]->t.w12) {
                    CCH *o = ch[i];
                    CCH *m = o->w60 == 0 ? o : o->w60;

                    for (j = 0; j < n; j++) {
                        if (ch[j] == m || ch[j]->w60 == m) {
                            int rc;

                            cut = 0;
                            rc = StarRec_SRC_discardFromQueue(ch[j]->src, m->t.w12, &cut);
                            ch[j]->t.l64 += cut;
                            if (rc != 0) {
                                c->s.w24++;
                                CC_LOG(2, s_sync_fatal, j);
                            }
                        }
                    }
                }
            }
        }
    }
    StarRec_SRC_getFreeEntries(h->src, &avail);
    under = 0;
    if (in != 0 && h->t.w12 > avail)
        under = 1;
    if (under) {
        c->w356 = 1;
        c->s.w12++;
        CC_LOG(3, s_overrun, h);
        h->t.w24++;
    }
    if (c->w8 == 0 && all && --c->w52 == 0) {
        cc_restart(c);
        for (i = 0; i < n; i++) {
            CCH *o = ch[i];
            _Bool ref = o->w60 == 0;
            int ce = -777777;
            CCH *m = o;
            int freq;
            int v;
            int busy;
            int again;
            int d;

            if (!ref)
                m = o->w60;
            o->b5 = 1;
            cc_time(o, time);
            if (o->t.w28 != o->t.w32) {
                c->s.w28++;
                c->w356 = 1;
                CC_LOG(1, s_correction, i);
            }
            do {
                v = o->t.w4;
                busy = o->b4;
                again = o->t.w4;
            } while ((v != again) | (busy != 0));
            d = v - o->t.w8;
            o->t.w8 = v;
            o->t.w28 += d * o->w32;
            if (d != 0) {
                c->s.w16++;
                c->w356 = 1;
                CC_LOG(3, s_underrun, i);
            }
            if (c->w352 != 0 || force != 0) {
                c->w356 = 0;
                if (ref) {
                    ce = o->w48 - c->w44;
                    ce += o->t.w24 * (int)(c->w16 * 1000000LL / (*c->ch)->w44);
                    ce -= (int)((o->t.w28 - o->t.w32) * 1000000LL / o->w40);
                    o->t.w32 = 0;
                    if (ce > c->w40 + 1000 || -ce > c->w40 + 1000) {
                        o->t.w32 = (long long)ce * o->w40 / 1000000;
                        c->s.w20++;
                        CC_LOG(3, s_excessive_ce, i, ce);
                    }
                }
                if (!pause) {
                    if (m->t.w32 != 0) {
                        o->t.w28 += m->t.w32;
                        o->t.w20 = 0;
                        freq = o->w40;
                        o->t.w48 = freq * 100;
                        CC_LOG(4, s_init_freq, i, freq);
                        StarRec_SRC_Write_setParam(o->src, 3, freq);
                    } else if (m->w56 == 0 && c->w352 != 0) {
                        int smooth;
                        int old;
                        int freq;
                        int span;
                        int gain;
                        int prev;

                        StarRec_SRC_Write_getParam(m->src, 3, &cur);
                        old = cur;
                        freq = cur;
                        if (ref) {
                            span = c->w32;
                            prev = o->t.w20;
                            gain = c->w24;
                            smooth = (long long)(old * 1000) * (span - (ce - prev)) / span;
                            o->t.w48 = smooth = (c->w56 * o->t.w48 + smooth) / (c->w56 + 10);
                            if (ABS(ce) > o->t.w44) {
                                freq = (long long)smooth * (span - ce * gain / 10) / (span * 100);
                                if (ABS(freq - old) > 1) {
                                    CC_LOG(4, s_hard_adjust, old, freq, i);
                                }
                            } else {
                                if (ce < 0)
                                    freq = (smooth + 120) / 100;
                                else
                                    freq = (smooth - 20) / 100;
                                if (ABS(freq - old) > 1)
                                    freq = (old + freq) / 2;
                            }
                            CC_LOG(5, s_adjustment, i, old, freq, smooth, ce, (int)o->t.l52, o->t.w16);
                            o->t.w20 = ce;
                        }
                        StarRec_SRC_Write_setParam(o->src, 3, freq);
                    } else if (ref) {
                        CC_LOG(5, s_reference, i, ce, (int)o->t.l52, o->t.w16);
                    }
                }
            }
            o->b5 = 0;
        }
    }
    if (pause && h->t.l52 != 0) {
        StarRec_SRC_getUsedEntries(h->src, &used);
        CC_LOG(6, s_queue_fill, h, used);
        if (used < h->t.w92 || h->t.w92 == -1) {
            CC_LOG(4, s_queue_lowest, h, used);
            h->t.w92 = used;
        }
    }
    if (!under && in != 0) {
        StarRec_SRC_Write_process(h->src, in, c->w16, &wrote);
        *done += wrote;
        if (h->t.w24 != 0 && !pause) {
            StarRec_SRC_getFreeEntries(h->src, &avail);
            if (h->t.w12 <= avail) {
                StarRec_SRC_Write_process(h->src, in, c->w16, &wrote);
                *done += wrote;
                h->t.w24--;
            }
        }
    }
    h->t.w72 = last;
    return 0;
}
