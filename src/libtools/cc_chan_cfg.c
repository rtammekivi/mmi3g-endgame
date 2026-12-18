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
