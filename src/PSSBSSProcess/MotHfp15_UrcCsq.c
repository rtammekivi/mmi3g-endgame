/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneCsq {
    int valid;
    int rssi;
    int ber;
};

struct MotHfp15 {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x94 - 0x8];
    unsigned char flags[0x450 - 0x94];
    char ind[0x948 - 0x450];
    char csq[4];
};

int FUN_081a3870(void *r, char **line, int *status, struct GPhoneCsq *out) __asm__("FUN_081a3870");
int GPhoneSrv_GetRegState(struct GPhoneSrv *d) __asm__("FUN_0815b3c4");
int FUN_081a3830(void *t) __asm__("FUN_081a3830");
int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v) __asm__("FUN_081674ac");
int GPhoneInd_GetValue(void *ind, unsigned int n) __asm__("FUN_08167ae4");
void MotHfp15_IndSignal(struct MotHfp15 *h, unsigned int n, int a, int v) __asm__("FUN_08193128");
int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534");
int GPhoneSrv_SetParam14(struct GPhoneSrv *s, int a, int b) __asm__("FUN_0815afac");

void MotHfp15_UrcCsq(struct MotHfp15 *d, char **p, int *status) __asm__("FUN_08195208");

void MotHfp15_UrcCsq(struct MotHfp15 *d, char **p, int *status)
{
    struct GPhoneCsq q;

    if (FUN_081a3870(d->csq, p, status, &q) == 0) {
        if (q.valid != 0) {
            if (q.rssi > 31) {
                if (GPhoneSrv_GetRegState(d->srv) == 1 || GPhoneSrv_GetRegState(d->srv) == 5) {
                    FUN_081a3830(d->csq);
                    GPhoneFlags_SetBit(d->flags, 22, 0);
                    MotHfp15_IndSignal(d, 3, 0, GPhoneInd_GetValue(d->ind, 3));
                } else
                    q.rssi = -1;
            }
            if (q.ber > 7)
                q.ber = -1;
            if (GPhoneFlags_TestBit(d->flags, 22) != 0)
                GPhoneSrv_SetParam14(d->srv, q.rssi, q.ber);
        }
    } else
        *status = 2;
}
