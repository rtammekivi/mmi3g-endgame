/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneCsq {
    int valid;
    int rssi;
    int ber;
};

struct AppleIphone {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x938 - 0x8];
    char csq[4];
};

int FUN_081a3870(void *r, char **line, int *status, struct GPhoneCsq *out) __asm__("FUN_081a3870");
int GPhoneSrv_SetParam14(struct GPhoneSrv *s, int a, int b) __asm__("FUN_0815afac");

void AppleIphone_UrcCsq(struct AppleIphone *h, char **line, int *status) __asm__("FUN_0819df9c");

void AppleIphone_UrcCsq(struct AppleIphone *h, char **line, int *status)
{
    struct GPhoneCsq q;

    if (FUN_081a3870(h->csq, line, status, &q) == 0) {
        if (q.valid != 0) {
            if (q.rssi > 31)
                q.rssi = -1;
            if (q.ber > 7)
                q.ber = -1;
            GPhoneSrv_SetParam14(h->srv, q.rssi, q.ber);
        }
    } else
        *status = 2;
}
