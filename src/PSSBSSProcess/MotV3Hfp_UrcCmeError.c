/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneJob;

struct GPhoneSrv;

struct MotV3Hfp {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x98 - 0x8];
    int err;
    char task[0x2d8 - 0x9c];
    char job2[0x2f8 - 0x2d8];
    int retries;
    char pad2fc[0x63c - 0x2fc];
    char pin[4];
};

int GPhoneSrv_GetState(struct GPhoneSrv *d) __asm__("FUN_0815b32c");
int FUN_081a3070(void *r) __asm__("FUN_081a3070");
int GPhoneParse_UInt(char **p, int *status, int *out, char c) __asm__("FUN_08163a84");
int GPhoneTask_GetCurrent(void *l, struct GPhoneJob **out) __asm__("FUN_08163820");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Finish(struct GPhoneJob *j, int result, unsigned int delay) __asm__("FUN_08167340");

void MotV3Hfp_UrcCmeError(struct MotV3Hfp *d, char **line, int *status) __asm__("FUN_0818fa24");

void MotV3Hfp_UrcCmeError(struct MotV3Hfp *d, char **line, int *status)
{
    int code = -1;
    struct GPhoneJob *cur;
    unsigned int delay = 100;
    int err = 0;

    if (GPhoneSrv_GetState(d->srv) == 2)
        FUN_081a3070(d->pin);
    GPhoneParse_UInt(line, status, &code, 0);
    if (*status == 1) {
        switch (code) {
            case 0:
                err = 0;
                break;
            case 3:
                err = 1;
                break;
            case 4:
                err = 2;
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
            default:
                err = 0;
                break;
        }
    }
    d->err = err;
    GPhoneTask_GetCurrent(d->task, &cur);
    if (cur != 0) {
        if (GPhoneJob_GetState(d->job2) == 3)
            delay = 3000;
        GPhoneJob_Finish(cur, 1, delay);
        d->retries = 0;
    } else {
        *status = 2;
    }
}
