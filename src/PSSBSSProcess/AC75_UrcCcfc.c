/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct AC75Slot {
    int id;
    int code;
    void *arg;
    int cls;
    char pad10[0x4c - 0x10];
};

struct AC75Job {
    char pad0[0x20];
};

struct AC75 {
    char pad0[0x18];
    struct GPhoneSrv *srv;
    char pad1c[0x28 - 0x1c];
    struct AC75Slot slot[2];
    char padc0[0x66c - 0xc0];
    struct AC75Job job[2];
};

struct AC75CallFwd {
    int reason;
    int cls;
    int active;
    char number[161];
    int type;
    int time;
};

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneParse_UInt(char **p, int *status, int *out, char c) __asm__("FUN_08163a84");
int GPhoneParse_QuotedString(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163b5c");
int GPhoneSrv_SendData(struct GPhoneSrv *d, int type, void **data, int len) __asm__("FUN_0815b2d0");

void AC75_UrcCcfc(struct AC75 *d, char **p, int *status, unsigned int idx) __asm__("FUN_0816b904");

void AC75_UrcCcfc(struct AC75 *d, char **p, int *status, unsigned int idx)
{
    struct AC75CallFwd cf;
    int mode;
    void *ptr;
    struct AC75Slot *slot = &d->slot[idx];

    if (GPhoneJob_GetState(&d->job[idx]) != 3 || slot->code != 67) {
        *status = 2;
    } else {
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
