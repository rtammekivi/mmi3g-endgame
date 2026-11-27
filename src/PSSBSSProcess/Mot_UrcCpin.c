/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneSrvRev {
    unsigned int version;
    int agFeatures;
};

struct GPhoneSrvType {
    char pad0[0x10];
    int f10;
    int f14;
    int f18;
    int f1c;
    int f20;
    int f24;
    int f28;
};

struct Mot {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x94 - 0x8];
    unsigned char flags[0x4b4 - 0x94];
    char clcc[0x6d4 - 0x4b4];
    char pin[0x788 - 0x6d4];
    char slc[0x9a0 - 0x788];
    char infoSeq[4];
};

extern char *mot_info_cmds[] __asm__("d_083b2c05+0x215f");

int FUN_081a31b0(void *pin, char **line, int *status, int *out) __asm__("FUN_081a31b0");
int GPhoneSrv_GetState(struct GPhoneSrv *d) __asm__("FUN_0815b32c");
int FUN_081a3088(void *t) __asm__("FUN_081a3088");
struct GPhoneSrvType *GPhoneSrv_GetType(struct GPhoneSrv *d) __asm__("FUN_0815b37a");
struct GPhoneSrvRev *GPhoneSrv_GetRevision(struct GPhoneSrv *d) __asm__("FUN_0815b390");
int GPhoneSlc_Start(void *s, int hfFeatures, int agFeatures, void (*cb)(), void *ctx, unsigned int timeout, unsigned int retry, void *info) __asm__("FUN_08167ea4");
void Mot_SlcDone() __asm__("FUN_08190b60");
void Mot_InfoSeqDone(struct Mot *h) __asm__("FUN_081909ac");
int FUN_081a588c(void *seq, char **cmds, void (*cb)(struct Mot *h), struct Mot *h, unsigned int delay, unsigned int timeout) __asm__("FUN_081a588c");
int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534");
int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v) __asm__("FUN_081674ac");
int FUN_081a243c(void *t) __asm__("FUN_081a243c");
int GPhoneSrv_SetParam7(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815ae9c");

void Mot_UrcCpin(struct Mot *h, char **line, int *status) __asm__("FUN_08191ee0");

void Mot_UrcCpin(struct Mot *h, char **line, int *status)
{
    register void *info asm ("r13") = 0;
    int pin;
    int st;
    int mask;
    int hf;

    if (FUN_081a31b0(h->pin, line, status, &pin) == 0) {
        st = GPhoneSrv_GetState(h->srv);
        if (pin == 2) {
            FUN_081a3088(h->pin);
            if (pin != st) {
                if (st == 1 || st == 3) {
                    mask = GPhoneSrv_GetType(h->srv)->f10
                        + (GPhoneSrv_GetType(h->srv)->f14 << 1)
                        + (GPhoneSrv_GetType(h->srv)->f18 << 2)
                        + (GPhoneSrv_GetType(h->srv)->f1c << 3)
                        + (GPhoneSrv_GetType(h->srv)->f20 << 4)
                        + (GPhoneSrv_GetType(h->srv)->f24 << 5)
                        + (GPhoneSrv_GetType(h->srv)->f28 << 6);
                    if (GPhoneSrv_GetRevision(h->srv)->version > 0x104)
                        GPhoneSlc_Start(h->slc, ~mask & 103, GPhoneSrv_GetRevision(h->srv)->agFeatures, Mot_SlcDone, h, 1000, 3000, info);
                    else
                        GPhoneSlc_Start(h->slc, ~mask & 7, GPhoneSrv_GetRevision(h->srv)->agFeatures, Mot_SlcDone, h, 1000, 3000, info);
                } else {
                    FUN_081a588c(h->infoSeq, mot_info_cmds, Mot_InfoSeqDone, h, 1000, 3000);
                }
            }
        } else if (GPhoneFlags_TestBit(h->flags, 19)) {
            GPhoneFlags_SetBit(h->flags, 19, 0);
            FUN_081a243c(h->clcc);
        }
        GPhoneSrv_SetParam7(h->srv, pin);
    } else {
        GPhoneSrv_SetParam7(h->srv, 0);
        *status = 2;
    }
}
