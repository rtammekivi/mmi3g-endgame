/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneCallFwd {
    int mode;
    int reason;
    int cls;
    char number[161];
    int type;
    int time;
};

struct AC75 {
    unsigned int b0 : 1;
    unsigned int b1 : 1;
    unsigned int b2 : 1;
    unsigned int : 29;
    char pad4[0x18 - 4];
    struct GPhoneSrv *srv;
};

int GPhoneParse_UInt(char **p, int *status, int *out, char c) __asm__("FUN_08163a84");
int GPhoneParse_QuotedString(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163b5c");
int GPhoneSrv_SendData(struct GPhoneSrv *d, int type, void *data, int len) __asm__("FUN_0815b2d0");

void AC75_UrcSCCFC(struct AC75 *d, char **line, int *status, int idx) __asm__("FUN_0816d3a0");

void AC75_UrcSCCFC(struct AC75 *d, char **line, int *status, int idx)
{
    struct GPhoneCallFwd cf;
    int reason;
    int mode;
    struct GPhoneCallFwd *p;

    GPhoneParse_UInt(line, status, &reason, ',');
    GPhoneParse_UInt(line, status, &mode, ',');
    cf.mode = mode;
    if (GPhoneParse_UInt(line, status, &cf.cls, ',') != 0) {
        GPhoneParse_QuotedString(line, status, cf.number, sizeof cf.number, ',');
        if (GPhoneParse_UInt(line, status, &cf.type, ',') != 0)
            GPhoneParse_UInt(line, status, &cf.time, 0);
        else
            cf.time = 0;
    } else {
        cf.number[0] = 0;
        cf.type = 0;
        cf.time = 0;
    }
    if (*status == 1) {
        cf.reason = reason;
        p = &cf;
        GPhoneSrv_SendData(d->srv, 2, &p, sizeof cf);
    }
    d->b2 = 0;
}
