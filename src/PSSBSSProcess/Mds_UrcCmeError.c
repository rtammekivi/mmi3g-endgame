/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneJob;

struct Mds {
    char pad0[0x98];
    int err;
    char pad9c[0x208 - 0x9c];
    char task[0x3b4 - 0x208];
    char job2[0x3d4 - 0x3b4];
    int retries;
};

int GPhoneParse_UInt(char **p, int *status, int *out, char c) __asm__("FUN_08163a84");
int GPhoneTask_GetCurrent(void *l, struct GPhoneJob **out) __asm__("FUN_08163820");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Finish(struct GPhoneJob *j, int result, unsigned int delay) __asm__("FUN_08167340");

void Mds_UrcCmeError(struct Mds *h, char **line, int *status) __asm__("FUN_0817ba8c");

void Mds_UrcCmeError(struct Mds *h, char **line, int *status)
{
    int code = -1;
    struct GPhoneJob *cur;
    unsigned int delay = 100;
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
    h->err = err;
    GPhoneTask_GetCurrent(h->task, &cur);
    if (cur != 0) {
        if (GPhoneJob_GetState(h->job2) == 3)
            delay = 3000;
        GPhoneJob_Finish(cur, 1, delay);
        h->retries = 0;
    } else {
        *status = 2;
    }
}
