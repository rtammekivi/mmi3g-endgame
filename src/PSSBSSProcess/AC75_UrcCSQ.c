/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneCsq {
    int valid;
    int rssi;
    int ber;
};

struct AC75 {
    char pad0[0x18];
    struct GPhoneSrv *srv;
    char pad1c[0x1154 - 0x1c];
    char r1154[4];
};

int FUN_081a3870(void *r, char **line, int *status, struct GPhoneCsq *out) __asm__("FUN_081a3870");
int GPhoneSrv_SetParam14(struct GPhoneSrv *s, int a, int b) __asm__("FUN_0815afac");

void AC75_UrcCSQ(struct AC75 *d, char **line, int *status) __asm__("FUN_0816c9b0");

void AC75_UrcCSQ(struct AC75 *d, char **line, int *status)
{
    struct GPhoneCsq q;

    if (FUN_081a3870(d->r1154, line, status, &q) == 0) {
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
