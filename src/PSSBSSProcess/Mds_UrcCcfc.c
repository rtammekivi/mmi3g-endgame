/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct MdsSlot {
    int id;
    int code;
    void *arg;
    int cls;
    char pad10[0x4c - 0x10];
};

struct MdsJob {
    char pad0[0x20];
};

struct Mds {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x10 - 0x8];
    struct MdsSlot slot;
    char pad5c[0x3d8 - 0x5c];
    struct MdsJob job;
};

struct MdsCallFwd {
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

void Mds_UrcCcfc(struct Mds *d, char **p, int *status) __asm__("FUN_0817a7d0");

void Mds_UrcCcfc(struct Mds *d, char **p, int *status)
{
    struct MdsCallFwd cf;
    int mode;
    void *ptr;
    struct MdsSlot *slot = &d->slot;

    if (GPhoneJob_GetState(&d->job) != 3 || slot->code != 67) {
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
