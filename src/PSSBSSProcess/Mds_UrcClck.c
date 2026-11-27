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

struct MdsLock {
    int status;
    int cls;
    int active;
};

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneParse_UInt(char **p, int *status, int *out, char c) __asm__("FUN_08163a84");
int GPhoneSrv_SendData(struct GPhoneSrv *d, int type, void **data, int len) __asm__("FUN_0815b2d0");

void Mds_UrcClck(struct Mds *d, char **p, int *status) __asm__("FUN_0817af30");

void Mds_UrcClck(struct Mds *d, char **p, int *status)
{
    struct MdsLock lk;
    int mode;
    void *ptr;
    struct MdsSlot *slot = &d->slot;

    if (GPhoneJob_GetState(&d->job) != 3 || slot->code != 66) {
        *status = 2;
    } else {
        if (GPhoneParse_UInt(p, status, &mode, ',') != 0)
            GPhoneParse_UInt(p, status, &lk.active, 0);
        else
            lk.active = 0;
        lk.status = mode;
        if (*status == 1) {
            ptr = &lk;
            lk.cls = slot->cls;
            GPhoneSrv_SendData(d->srv, 1, &ptr, sizeof lk);
        }
    }
}
