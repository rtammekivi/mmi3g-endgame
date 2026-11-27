/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneCsq {
    int valid;
    int rssi;
    int ber;
};

struct Hfp10Clcc {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x94 - 0x8];
    unsigned char features[0x464 - 0x94];
    char ind[0x93c - 0x464];
    char csq[4];
};

int FUN_081a3870(void *r, char **line, int *status, struct GPhoneCsq *out) __asm__("FUN_081a3870");
int GPhoneSrv_GetRegState(struct GPhoneSrv *d) __asm__("FUN_0815b3c4");
int FUN_081a3830(void *t) __asm__("FUN_081a3830");
int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v) __asm__("FUN_081674ac");
int GPhoneInd_GetValue(void *ind, unsigned int n) __asm__("FUN_08167ae4");
void Hfp10Clcc_IndSignal(struct Hfp10Clcc *h, unsigned int n, int a, int v) __asm__("FUN_08196638");
int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534");
int GPhoneSrv_SetParam14(struct GPhoneSrv *s, int a, int b) __asm__("FUN_0815afac");

void Hfp10Clcc_UrcCsq(struct Hfp10Clcc *h, char **line, int *status) __asm__("FUN_08198564");

void Hfp10Clcc_UrcCsq(struct Hfp10Clcc *h, char **line, int *status)
{
    struct GPhoneCsq q;

    if (FUN_081a3870(h->csq, line, status, &q) == 0) {
        if (q.valid != 0) {
            if (q.rssi > 31) {
                if (GPhoneSrv_GetRegState(h->srv) == 1 || GPhoneSrv_GetRegState(h->srv) == 5) {
                    FUN_081a3830(h->csq);
                    GPhoneFlags_SetBit(h->features, 22, 0);
                    Hfp10Clcc_IndSignal(h, 3, 0, GPhoneInd_GetValue(h->ind, 3));
                } else
                    q.rssi = -1;
            }
            if (q.ber > 7)
                q.ber = -1;
            if (GPhoneFlags_TestBit(h->features, 22) != 0)
                GPhoneSrv_SetParam14(h->srv, q.rssi, q.ber);
        }
    } else
        *status = 2;
}
