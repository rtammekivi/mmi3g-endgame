/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneTaskCmd {
    int id;
    int code;
    char *at;
};

struct AC75Csim {
    int busy;
    int f4;
    unsigned int rec;
    int fc;
    char plmn[5][6];
    char pad2e[0x34 - 0x2e];
    char f34;
    char pad35[0x38 - 0x35];
    int f38;
};

struct AC75 {
    char pad0[0x284];
    char task[2][28];
    char pad2bc[0x163c - 0x2bc];
    struct AC75Csim csim;
};

extern char s_08355cd4[] __asm__("s_08355cd4");
extern char s_0835573c[] __asm__("s_0835573c");
extern char s_0835587c[] __asm__("s_0835587c");

int GPhoneParse_UInt(char **p, int *status, unsigned int *out, char c) __asm__("FUN_08163a84");
int GPhoneTask_GetCurrent(void *l, struct GPhoneTaskCmd **out) __asm__("FUN_08163820");
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n) __asm__("FUN_08046da0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GPhoneParse_String(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163f38");
int hex2bin(char *hex, char *out) __asm__("hex2bin");

void AC75_UrcCRSM(struct AC75 *d, char **line, int *status, int idx) __asm__("FUN_0816c4ac");

void AC75_UrcCRSM(struct AC75 *d, char **line, int *status, int idx)
{
    char resp[40];
    unsigned int sw1 = 0;
    unsigned int sw2 = 0;
    struct GPhoneTaskCmd *cur;
    unsigned int n;
    char *p;
    unsigned int i;

    GPhoneParse_UInt(line, status, &sw1, ',');
    GPhoneParse_UInt(line, status, &sw2, ',');
    GPhoneTask_GetCurrent(d->task[idx], &cur);
    if (StarRec_PAL_strncmp(cur->at, s_08355cd4, 20) == 0
        || StarRec_PAL_strcmp(cur->at, s_0835573c) == 0) {
        GPhoneParse_String(line, status, resp, 40, 0);
        if (*status != 1)
            return;
        n = d->csim.rec;
        if (n <= 4) {
            d->csim.plmn[n][0] = resp[1];
            d->csim.plmn[n][1] = resp[0];
            d->csim.plmn[n][2] = resp[3];
            d->csim.plmn[n][3] = resp[2];
            d->csim.plmn[n][4] = resp[5];
            d->csim.plmn[n][5] = resp[4];
            p = d->csim.plmn[n];
            for (i = 0; i < 6; i++, p++)
                if (*p == 'F')
                    *p = 0;
            d->csim.rec++;
            if (d->csim.plmn[n][0] == 0)
                d->csim.rec = 5;
        } else
            *status = 2;
    } else if (StarRec_PAL_strcmp(cur->at, s_0835587c) == 0) {
        d->csim.f34 = 0;
        d->csim.f38 = 0;
        GPhoneParse_String(line, status, resp, 40, 0);
        if (*status == 1) {
            resp[30] = 0;
            if (hex2bin(&resp[28], &d->csim.f34) != 0)
                d->csim.f34 = 0;
        }
    }
}
