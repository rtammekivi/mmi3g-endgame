/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Psc {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x1cc - 0x8];
    char tasks[0x584 - 0x1cc];
    char job[0x10d5 - 0x584];
    unsigned char cregPoll;
};

int GPhoneSrv_GetState(struct GPhoneSrv *d) __asm__("FUN_0815b32c");
int GPhoneTask_Add(void *l, void *job, unsigned int arg, unsigned int delay, unsigned int timeout) __asm__("FUN_08163438");

void Psc_CregPollDone(struct Psc *d, unsigned int n) __asm__("FUN_081815bc");

void Psc_CregPollDone(struct Psc *d, unsigned int n)
{
    unsigned int delay = 15000;

    if (GPhoneSrv_GetState(d->srv) == 2 && n > 1)
        delay = 500;
    if (d->cregPoll == 1)
        GPhoneTask_Add(d->tasks, d->job, 10, delay, 2000);
}
