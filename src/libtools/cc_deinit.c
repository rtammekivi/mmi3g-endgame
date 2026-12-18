typedef struct CCChan {
    int w0, w4, w8, w12, w16, w20, w24;
    void *src;
} CCChan;

typedef struct CC {
    CCChan **ch;
    int n;
    int state;
    int dir;
} CC;

int StarRec_SRC_Write_close(void **ph);
int StarRec_SRC_Read_close(void **ph);
void internStarRec_PAL_free(void *p);

int StarRec_CC_Deinit(CC *h)
{
    int r;
    int i;
    int ok = h != 0;

    if (!ok)
        return 4;
    for (i = 0; i < h->n; i++) {
        if (h->ch[i]->src != 0) {
            if (h->dir != 0)
                r = StarRec_SRC_Write_close(&h->ch[i]->src);
            else
                r = StarRec_SRC_Read_close(&h->ch[i]->src);
            if (r != 0)
                return 4;
        }
        internStarRec_PAL_free(h->ch[i]);
    }
    internStarRec_PAL_free(h->ch);
    internStarRec_PAL_free(h);
    return 0;
}

typedef struct CCChanCfg {
    int w0, w4, w8, w12, w16, w20, w24, w28, w32, w36, w40;
} CCChanCfg;

int StarRec_CC_ChannelConfig_Normal(CCChanCfg *c)
{
    int rc = 4;
    int ok = c != 0;
    if (ok) {
        c->w24 = 2;
        c->w0 = -1;
        c->w4 = -1;
        c->w8 = -1;
        c->w12 = 0;
        c->w32 = 0;
        c->w16 = -1;
        c->w28 = 300;
        c->w20 = 0;
        c->w36 = 0;
        c->w40 = 0;
        rc = 0;
    }
    return rc;
}
