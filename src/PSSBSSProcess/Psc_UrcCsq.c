/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Psc {
    void *phone;
    struct GPhoneSrv *srv;
};

int GPhoneParse_Int(char **p, int *status, int *out, char c) __asm__("FUN_08163af8");
int GPhoneSrv_SetParam14(struct GPhoneSrv *s, int a, int b) __asm__("FUN_0815afac");

void Psc_UrcCsq(struct Psc *d, char **p, int *status) __asm__("FUN_08185398");

void Psc_UrcCsq(struct Psc *d, char **p, int *status)
{
    int rssi = -1;
    int ber = -1;

    GPhoneParse_Int(p, status, &rssi, ',');
    GPhoneParse_Int(p, status, &ber, 0);
    if (rssi > 31)
        rssi = -1;
    if (ber > 7)
        ber = -1;
    if (*status == 1)
        GPhoneSrv_SetParam14(d->srv, rssi, ber);
}
