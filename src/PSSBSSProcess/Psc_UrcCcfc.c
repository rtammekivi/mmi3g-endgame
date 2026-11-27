/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct PscSlot {
    int id;
    int code;
    void *arg;
    int cls;
};

struct Psc {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0xc - 0x8];
    struct PscSlot slot;
    char pad1c[0x39c - 0x1c];
    int jobState;
};

struct PscCallFwd {
    int reason;
    int cls;
    int active;
    char number[161];
    int type;
    int time;
};

int GPhoneParse_UInt(char **p, int *status, int *out, char c) __asm__("FUN_08163a84");
int GPhoneParse_QuotedString(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163b5c");
int GPhoneSrv_SendData(struct GPhoneSrv *d, int type, void **data, int len) __asm__("FUN_0815b2d0");

void Psc_UrcCcfc(struct Psc *d, char **p, int *status) __asm__("FUN_08183994");

void Psc_UrcCcfc(struct Psc *d, char **p, int *status)
{
    struct PscCallFwd cf;
    int mode;
    void *ptr;
    struct PscSlot *slot = &d->slot;

    if (d->jobState == 3 && slot->code == 67) {
        GPhoneParse_UInt(p, status, &mode, ',');
        cf.reason = mode;
        if (GPhoneParse_UInt(p, status, &cf.active, ',') != 0) {
            GPhoneParse_QuotedString(p, status, cf.number, 161, ',');
            if (GPhoneParse_UInt(p, status, &cf.type, ',') != 0)
                GPhoneParse_UInt(p, status, &cf.time, 0);
            else
                cf.time = 0;
        } else {
            cf.number[0] = 0;
            cf.type = 0;
            cf.time = 0;
        }
        if (*status == 1) {
            ptr = &cf;
            cf.cls = slot->cls;
            GPhoneSrv_SendData(d->srv, 2, &ptr, sizeof cf);
        }
    }
}
