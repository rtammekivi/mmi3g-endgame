/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneJob {
    char pad0[0x8];
    const char *cmd;
};

struct MotHfp15 {
    char pad0[0x9c];
    int err;
    char task[0x33c - 0xa0];
    char job2[0x35c - 0x33c];
    int retries;
};

extern const char s_083592b0[] __asm__("s_083592b0");

int GPhoneParse_UInt(char **p, int *status, int *out, char c) __asm__("FUN_08163a84");
int GPhoneTask_GetCurrent(void *l, struct GPhoneJob **out) __asm__("FUN_08163820");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n) __asm__("FUN_08046da0");
int GPhoneJob_Finish(struct GPhoneJob *j, int result, unsigned int delay) __asm__("FUN_08167340");

void MotHfp15_UrcCmeError(struct MotHfp15 *d, char **line, int *status) __asm__("FUN_081957a0");

void MotHfp15_UrcCmeError(struct MotHfp15 *d, char **line, int *status)
{
    int code = -1;
    struct GPhoneJob *cur;
    unsigned int delay = 100;
    int pb = 0;
    int result = 1;
    int err = 0;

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
                err = 0;
                pb = 1;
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
        if (pb == 1)
            if (StarRec_PAL_strncmp(cur->cmd, s_083592b0, 8) == 0)
                result = 0;
        GPhoneJob_Finish(cur, result, delay);
        d->retries = 0;
    } else {
        *status = 2;
    }
}
