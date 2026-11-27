/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Psc {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x1cc - 0x8];
    char tasks[0x560 - 0x1cc];
    char job[0x10d9 - 0x560];
    unsigned char csqPoll;
};

int GPhoneSrv_GetState(struct GPhoneSrv *d) __asm__("FUN_0815b32c");
int GPhoneTask_Add(void *l, void *job, unsigned int arg, unsigned int delay, unsigned int timeout) __asm__("FUN_08163438");

void Psc_CsqPollDone(struct Psc *d, unsigned int n) __asm__("FUN_08181628");

void Psc_CsqPollDone(struct Psc *d, unsigned int n)
{
    unsigned int delay = 15000;

    if (GPhoneSrv_GetState(d->srv) == 2 && n > 1)
        delay = 500;
    if (d->csqPoll == 1)
        GPhoneTask_Add(d->tasks, d->job, 10, delay, 2000);
}
