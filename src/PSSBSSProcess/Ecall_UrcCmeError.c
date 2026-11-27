/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;
struct GPhoneJob;

struct GPhoneReq {
    int id;
    int code;
};

struct Ecall {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x14 - 0x8];
    struct GPhoneReq req;
    char pad1c[0x1c8 - 0x1c];
    int err;
    char task[0x688 - 0x1cc];
    char job[0x6a8 - 0x688];
    int pending;
};

int GPhoneParse_UInt(char **p, int *status, int *out, char c) __asm__("FUN_08163a84");
int GPhoneTask_GetCurrent(void *l, struct GPhoneJob **out) __asm__("FUN_08163820");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Finish(struct GPhoneJob *j, int result, unsigned int delay) __asm__("FUN_08167340");
int GPhoneSrv_SelectLine(struct GPhoneSrv *d, unsigned int sel) __asm__("FUN_0815bae8");
int GPhoneSrv_SetParam7(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815ae9c");

void Ecall_UrcCmeError(struct Ecall *d, char **line, int *status) __asm__("FUN_081a09f0");

void Ecall_UrcCmeError(struct Ecall *d, char **line, int *status)
{
    int code = -1;
    struct GPhoneJob *cur;
    unsigned int delay = 100;
    int err = 0;

    GPhoneTask_GetCurrent(d->task, &cur);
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
                if (d->req.code == 10)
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
                err = 0;
                break;
            default:
                err = 0;
                break;
            }
        }
        d->err = err;
        if (GPhoneJob_GetState(d->job) == 3) {
            delay = 3000;
            if (d->pending == 0)
                delay = 1000;
        }
        GPhoneJob_Finish(cur, 1, delay);
        d->pending = 0;
    } else
        *status = 2;
}
