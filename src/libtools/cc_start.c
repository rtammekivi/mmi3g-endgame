#include "cc.h"
#include "cc_log.h"

typedef struct SrcConfig {
    int w0;
    int w4;
    int w8;
    int w12;
    int w16;
    int w20;
    int w24;
    short w28;
    short w30;
    int w32;
} SrcConfig;

extern const char s_output[] __asm__("s_00078f8c") __attribute__((visibility("hidden")));
extern const char s_input[] __asm__("s_00078f94") __attribute__((visibility("hidden")));
extern const char s_title[] __asm__("s_00078f9c") __attribute__((visibility("hidden")));
extern const char s_con_qr[] __asm__("s_00078fa4") __attribute__((visibility("hidden")));
extern const char s_con_sod[] __asm__("s_00078fb4") __attribute__((visibility("hidden")));
extern const char s_queue_size[] __asm__("s_00078fc8") __attribute__((visibility("hidden")));
extern const char s_start_fail[] __asm__("s_00078fe0") __attribute__((visibility("hidden")));
extern int cc_max(CC *c) __asm__("FUN_00029dc0");
extern int StarRec_SRC_Write_open(int *src, const SrcConfig *g);
extern int StarRec_SRC_Read_open(int *src, const SrcConfig *g);
extern int StarRec_SRC_Write_close(int *src);
extern int StarRec_SRC_Read_close(int *src);

static inline int cc_master(CC *c)
{
    int i;

    for (i = 0; i < c->n; i++) {
        if (c->ch[i]->w56 != 0)
            return i;
    }
    return -1;
}

int StarRec_CC_Start(CC *c)
{
    CC_LOG_BUFFERS;
    int i;
    int max;
    int min = 0x7fffffff;
    CCH **ch;
    int far = 0;
    int m;
    int q;
    int sod;
    SrcConfig g;

    {
        int ok = c != 0;

        if (!ok)
            return 4;
    }
    if (c->n == 0)
        return 4;
    {
        int ok = cc_master(c) >= 0 || c->w12 != 0;

        if (!ok)
            return 4;
    }
    ch = c->ch;
    max = cc_max(c);
    for (i = 0; i < c->n; i++) {
        if (ch[i]->t.w44 > far)
            far = ch[i]->t.w44;
        if (ch[i]->w36 < min)
            min = ch[i]->w36;
    }
    c->w40 = (int)((long long)c->w32 * c->w28 / (c->w24 * 48000)) + far + 1;
    CC_LOG(4, s_title, c->w12 != 0 ? s_output : s_input);
    CC_LOG(4, s_con_qr, c->w40);
    q = c->w40 + max;
    c->w44 = c->w12 != 0 ? c->w20 + (int)(c->w16 * 1000000LL / c->ch[0]->w44) + max + q : q + 1000;
    CC_LOG(4, s_con_sod, c->w44);
    m = cc_master(c);
    for (i = 1; i < c->n; i++) {
        if ((ch[i]->w56 != 0) & (m != i))
            ch[i]->w60 = c->ch[m];
    }
    for (i = 0; i < c->n; i++) {
        CCH *h = ch[i];
        int size;
        int rc;

        h->t.w0 = (int)((long long)c->w20 * c->ch[i]->w40 / 1000000) + 2 * h->w32;
        h->t.w12 = c->w16 * h->w40 / h->w44 * 257 / 256 + 3;
        g.w0 = h->w56 == 0 && c->w352 != 0;
        g.w4 = c->w12 != 0 ? h->w44 : h->w40;
        g.w8 = c->w12 != 0 ? h->w40 : h->w44;
        size = 2 * (c->w40 + max) + (int)(c->w16 * 1000000LL / c->ch[0]->w44) + c->w20 + c->w48 + h->w36 - min + 1000;
        if (c->w12 != 0)
            size += c->w44 + (int)(c->w16 * 1000000LL / c->ch[0]->w44) + c->w36;
        g.w12 = (int)((long long)size * c->ch[i]->w40 / 1000000);
        if (g.w12 < h->t.w60)
            g.w12 = h->t.w60;
        CC_LOG(4, s_queue_size, i, g.w12);
        g.w16 = c->w12 != 0 ? c->w16 : h->w32;
        g.w20 = c->w12 != 0 ? h->w32 : c->w16;
        g.w24 = 1;
        g.w28 = 0;
        g.w30 = 0;
        g.w32 = h->t.w88;
        rc = c->w12 != 0 ? StarRec_SRC_Write_open(&h->src, &g) : StarRec_SRC_Read_open(&h->src, &g);
        if (rc != 0) {
            int j;

            for (j = i - 1; j >= 0; j--) {
                int r;

                if (c->w12 != 0)
                    r = StarRec_SRC_Write_close(&ch[j]->src);
                else
                    r = StarRec_SRC_Read_close(&ch[j]->src);
                if (r != 0)
                    return 4;
            }
            CC_LOG(1, s_start_fail, rc);
            return 3;
        }
    }
    for (i = 0; i < c->n; i++)
        ch[i]->w36 -= min;
    c->w8 = 1;
    return 0;
}
