/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Psc {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x1cc - 0x8];
    char tasks[0x4a0 - 0x1cc];
    char job[0x10d6 - 0x4a0];
    unsigned char cindPoll;
};

int GPhoneTask_Add(void *l, void *job, unsigned int arg, unsigned int delay, unsigned int timeout) __asm__("FUN_08163438");

void Psc_CindPollDone(struct Psc *d, unsigned int status) __asm__("FUN_08181008");

void Psc_CindPollDone(struct Psc *d, unsigned int status)
{
    unsigned int delay = 1000;

    if (status == 0)
        delay = 60000;
    if (d->cindPoll == 1)
        GPhoneTask_Add(d->tasks, d->job, 100, delay, 2000);
}
