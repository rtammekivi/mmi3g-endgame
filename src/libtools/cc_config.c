typedef struct CCConfig {
    int w0;
    int w4;
    int w8;
    int w12;
    int w16;
    int w20;
    int w24;
    int w28;
    int w32;
    int w36;
    int w40;
    long long l44;
    int w52;
} CCConfig;

int StarRec_CC_ControlConfig_Normal(CCConfig *c)
{
    int ok = c != 0;

    if (ok) {
        c->w12 = 4;
        c->w4 = -1;
        c->w20 = 1000000;
        c->w36 = 0;
        c->w24 = 50000;
        c->w40 = 0;
        c->w28 = 5000;
        c->w16 = 500;
        c->w32 = 100;
        c->w8 = 15000;
        c->l44 = 0;
        c->w0 = -1;
        c->w52 = 1;
        return 0;
    }
    return 4;
}
