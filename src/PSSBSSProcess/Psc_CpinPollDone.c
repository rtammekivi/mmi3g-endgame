/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Psc {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x1b8 - 0x8];
    int f1b8;
    char pad1bc[0x1cc - 0x1bc];
    char tasks[0x550 - 0x1cc];
    char job[0x10d4 - 0x550];
    unsigned char polling;
    char pad10d5[0x1100 - 0x10d5];
    int f1100;
    unsigned int retries;
};

int GPhoneSrv_GetSignal(struct GPhoneSrv *d) __asm__("FUN_0815b3de");
int GPhoneSrv_GetState(struct GPhoneSrv *d) __asm__("FUN_0815b32c");
int GPhoneSrv_SetParam17(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815aee0");
int GPhoneSrv_SetParam7(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815ae9c");
int GPhoneTask_Add(void *l, void *job, unsigned int arg, unsigned int delay, unsigned int timeout) __asm__("FUN_08163438");

void Psc_CpinPollDone(struct Psc *d, unsigned int status) __asm__("FUN_08181468");

void Psc_CpinPollDone(struct Psc *d, unsigned int status)
{
    unsigned int delay = 2000;

    switch (status) {
    case 0:
        if (GPhoneSrv_GetSignal(d->srv) != 4)
            GPhoneSrv_SetParam17(d->srv, 2);
        d->retries = 0;
        break;
    case 1:
        if (GPhoneSrv_GetSignal(d->srv) != 4 && d->f1b8 == 3 && d->f1100 == 0) {
            if (d->retries > 1) {
                GPhoneSrv_SetParam17(d->srv, 1);
                d->retries = 0;
            } else
                d->retries++;
        }
        break;
    case 2:
        GPhoneSrv_SetParam7(d->srv, 0);
        break;
    default:
        GPhoneSrv_SetParam7(d->srv, 0);
        break;
    }
    if (GPhoneSrv_GetState(d->srv) == 2)
        delay = 3000;
    if (d->polling == 1)
        GPhoneTask_Add(d->tasks, d->job, 100, delay, 2000);
}
