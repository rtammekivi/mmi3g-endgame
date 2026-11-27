/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneUssd {
    int mode;
    char text[0x2dc];
    int dcs;
};

struct Psc {
    void *phone;
    struct GPhoneSrv *srv;
};

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int GPhoneParse_UInt(char **p, int *status, int *out, char c) __asm__("FUN_08163a84");
int GPhoneParse_QuotedString(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163b5c");
int GPhoneSrv_SendData(struct GPhoneSrv *d, int type, void *data, int len) __asm__("FUN_0815b2d0");

void Psc_UrcCusd(struct Psc *d, char **p, int *status) __asm__("FUN_08185410");

void Psc_UrcCusd(struct Psc *d, char **p, int *status)
{
    struct GPhoneUssd u;
    struct GPhoneUssd *pu;

    memset(&u, 0, sizeof u);
    GPhoneParse_UInt(p, status, &u.mode, ',');
    GPhoneParse_QuotedString(p, status, u.text, 0x2d9, ',');
    GPhoneParse_UInt(p, status, &u.dcs, 0);
    if (*status == 1) {
        pu = &u;
        GPhoneSrv_SendData(d->srv, 9, &pu, sizeof u);
    }
}
