#include "cc.h"
#include "cc_log.h"

extern const char s_output_data[] __asm__("s_00079014") __attribute__((visibility("hidden")));
extern int StarRec_SRC_getUsedEntries(int src, int *n);
extern int StarRec_SRC_discardFromQueue(int src, int n, int *done);
extern int StarRec_SRC_Write_getData(int src, short *data, int n, int *done);

int StarRec_CC_OutputData(CCH *h, short *data, int *played, int *last, int *n)
{
    CC_LOG_BUFFERS;
    CC *c;
    int used;
    int gone;
    int got;
    int mute = 0;
    int ending;
    int i;

    CC_LOG(6, s_output_data, h);
    c = h->c;
    *last = mute;
    *n = h->w32;
    ending = h->t.w72;
    h->b4 = 1;
    h->t.l52++;
    h->l20 = c->clock();
    StarRec_SRC_getUsedEntries(h->src, &used);
    if (c->w8 != 0) {
        mute = 1;
        if (h->w8 != 0)
            h->w8--;
    } else if (h->b5 == 0 && h->w16 != h->t.w28) {
        int skip = h->t.w28 - h->w16;

        if (skip < 0)
            mute = 1;
        else {
            int k = skip;

            if (used - h->w32 < k)
                k = used - h->w32;
            if (k > 0) {
                h->w16 += k;
                StarRec_SRC_discardFromQueue(h->src, k, &gone);
                h->t.l64 += gone;
            }
        }
    }
    if (ending != 0) {
        StarRec_SRC_Write_getData(h->src, data, h->w32, &got);
        *n = got;
        h->t.l64 += got;
        *last = got == used;
    } else if (mute != 0) {
        for (i = 0; i < h->w32; i++)
            data[i] = 0;
        h->w16 -= h->w32;
    } else if (h->w32 > used) {
        for (i = 0; i < h->w32; i++)
            data[i] = 0;
        h->t.w4++;
    } else {
        StarRec_SRC_Write_getData(h->src, data, h->w32, &got);
        h->t.l64 += got;
    }
    h->b4 = 0;
    {
        long long total = h->t.l64;

        *played = total - h->t.l76;
        h->t.l76 = total;
    }
    return 0;
}
