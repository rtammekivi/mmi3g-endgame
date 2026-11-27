/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneUssd {
    int mode;
    char text[0x2dc];
    int dcs;
};

struct Mds {
    unsigned int b0 : 1;
    unsigned int b1 : 1;
    unsigned int ussd : 1;
    unsigned int : 29;
    struct GPhoneSrv *srv;
    char pad8[0x3d8 - 0x8];
    char job[4];
};

extern char empty[] __asm__("d_08356f45+3");

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int GPhoneParse_UInt(char **p, int *status, int *out, char c) __asm__("FUN_08163a84");
int GPhoneParse_QuotedString(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163b5c");
int FUN_08046bc4(char *in, int len, char *out, int max) __asm__("FUN_08046bc4");
int FUN_08046e9c(char *in, int len, char *out, int max) __asm__("FUN_08046e9c");
int GPhoneSrv_SendData(struct GPhoneSrv *d, int type, void *data, int len) __asm__("FUN_0815b2d0");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Trigger(void *j) __asm__("FUN_08167388");

void Mds_UrcCusd(struct Mds *d, char **line, int *status) __asm__("FUN_0817b760");

void Mds_UrcCusd(struct Mds *d, char **line, int *status)
{
    char raw[0x2d9];
    struct GPhoneUssd u;
    struct GPhoneUssd *pu;
    int r;
    void *j;

    raw[0] = empty[0];
    memset(raw + 1, 0, sizeof raw - 1);
    memset(&u, 0, sizeof u);
    if ((r = GPhoneParse_UInt(line, status, &u.mode, ',')) != 0) {
        if (GPhoneParse_QuotedString(line, status, raw, sizeof raw, ',') != 0) {
            if (FUN_08046bc4(raw, -1, u.text, sizeof raw) != 0)
                *status = 2;
            GPhoneParse_UInt(line, status, &u.dcs, 0);
        } else if (FUN_08046e9c(raw, -1, u.text, sizeof raw) != 0)
            *status = 2;
    } else {
        u.dcs = r;
        u.text[0] = r;
    }
    if (*status != 1) {
        u.mode = 4;
        u.dcs = 0;
        u.text[0] = 0;
    }
    pu = &u;
    GPhoneSrv_SendData(d->srv, 9, &pu, sizeof u);
    j = d->job;
    if (GPhoneJob_GetState(j) == 1 && d->ussd)
        GPhoneJob_Trigger(j);
    d->ussd = 0;
}
