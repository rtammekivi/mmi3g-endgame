/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneCsq {
    int valid;
    int rssi;
    int ber;
};

struct SieHfp {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x73c - 0x8];
    char csq[4];
};

int FUN_081a3870(void *r, char **line, int *status, struct GPhoneCsq *out) __asm__("FUN_081a3870");
int GPhoneSrv_SetParam14(struct GPhoneSrv *s, int a, int b) __asm__("FUN_0815afac");

void SieHfp_UrcCsq(struct SieHfp *d, char **p, int *status) __asm__("FUN_0818a194");

void SieHfp_UrcCsq(struct SieHfp *d, char **p, int *status)
{
    struct GPhoneCsq q;

    if (FUN_081a3870(d->csq, p, status, &q) == 0) {
        if (q.valid != 0) {
            if (q.rssi > 31)
                q.rssi = -1;
            if (q.ber > 7)
                q.ber = -1;
            GPhoneSrv_SetParam14(d->srv, q.rssi, q.ber);
        }
    } else
        *status = 2;
}
