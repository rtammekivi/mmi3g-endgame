/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;
struct GPhoneJob;

struct GPhoneUssd {
    int mode;
    char text[0x2dc];
    int dcs;
};

struct GPhoneReq {
    int id;
    int code;
    char pad8[76 - 8];
};

struct AC75 {
    unsigned int b0 : 1;
    unsigned int b1 : 1;
    unsigned int ussd : 1;
    unsigned int : 29;
    char pad4[0x18 - 4];
    struct GPhoneSrv *srv;
    char pad1c[0x28 - 0x1c];
    struct GPhoneReq req[2];
    char padc0[0x274 - 0xc0];
    int err[2];
    unsigned int cms;
    char pad280[0x284 - 0x280];
    char task[2][28];
    char pad2bc[0x66c - 0x2bc];
    char job[2][32];
    char pad6ac[0xb9c - 0x6ac];
    char job2[2][32];
    int retries[2];
    char padbe4[0x10a0 - 0xbe4];
    char pin[4];
};

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int GPhoneSrv_GetState(struct GPhoneSrv *d) __asm__("FUN_0815b32c");
int FUN_081a3070(void *r) __asm__("FUN_081a3070");
int GPhoneTask_GetCurrent(void *l, struct GPhoneJob **out) __asm__("FUN_08163820");
int GPhoneParse_UInt(char **p, int *status, int *out, char c) __asm__("FUN_08163a84");
int GPhoneSrv_SelectLine(struct GPhoneSrv *d, unsigned int sel) __asm__("FUN_0815bae8");
int GPhoneSrv_SetParam7(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815ae9c");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Finish(struct GPhoneJob *j, int result, unsigned int delay) __asm__("FUN_08167340");
int GPhoneSrv_SendData(struct GPhoneSrv *d, int type, void *data, int len) __asm__("FUN_0815b2d0");
int GPhoneJob_Trigger(void *j) __asm__("FUN_08167388");

void AC75_UrcCMEError(struct AC75 *d, char **line, int *status, int idx) __asm__("FUN_0816ccb4");

void AC75_UrcCMEError(struct AC75 *d, char **line, int *status, int idx)
{
    unsigned int delay = 100;
    int err = 0;
    void *j;
    struct GPhoneUssd u;
    struct GPhoneJob *cur;
    int code = -1;
    struct GPhoneUssd *pu;

    if (GPhoneSrv_GetState(d->srv) == 2)
        FUN_081a3070(d->pin);
    GPhoneTask_GetCurrent(d->task[idx], &cur);
    if (cur != 0) {
        GPhoneParse_UInt(line, status, &code, 0);
        if (*status == 1) {
            switch (code) {
            case 0:
                err = 0;
                break;
            case 1:
                err = 0;
                break;
            case 3:
                err = 1;
                break;
            case 4:
                err = 2;
                break;
            case 5:
                err = 0;
                break;
            case 10:
                err = 3;
                break;
            case 11:
                err = 4;
                break;
            case 12:
                err = 5;
                break;
            case 13:
                err = 6;
                break;
            case 14:
                err = 7;
                break;
            case 16:
                err = 8;
                break;
            case 17:
                err = 9;
                break;
            case 18:
                err = 10;
                break;
            case 20:
                err = 11;
                break;
            case 21:
                err = 12;
                break;
            case 23:
                err = 13;
                break;
            case 24:
                err = 14;
                break;
            case 25:
                err = 15;
                break;
            case 26:
                err = 16;
                break;
            case 27:
                err = 17;
                break;
            case 30:
                err = 18;
                break;
            case 32:
                err = 19;
                break;
            case 132:
                err = 20;
                break;
            case 256:
                err = 21;
                break;
            case 257:
                err = 22;
                if (d->req[idx].code == 10)
                    GPhoneSrv_SelectLine(d->srv, 6);
                break;
            case 258:
                err = 23;
                break;
            case 262:
                err = 24;
                break;
            case 770:
                GPhoneSrv_SetParam7(d->srv, 7);
                break;
            case 771:
                err = 25;
                break;
            default:
                err = 0;
                break;
            }
        }
        d->err[idx] = err;
        if (GPhoneJob_GetState(d->job2[idx]) == 3) {
            delay = d->retries[idx] ? 3000 : 1000;
        }
        GPhoneJob_Finish(cur, 1, delay);
        d->retries[idx] = 0;
    } else {
        *status = 2;
        j = d->job[idx];
        if (GPhoneJob_GetState(j) == 1 && d->ussd) {
            memset(&u, 0, sizeof u);
            u.mode = 4;
            pu = &u;
            GPhoneSrv_SendData(d->srv, 9, &pu, sizeof u);
            d->ussd = 0;
            GPhoneJob_Trigger(j);
        }
    }
}
