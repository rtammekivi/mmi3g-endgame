/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Psc {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x1cc - 0x8];
    char tasks[0x4fc - 0x1cc];
    char job[0x10d8 - 0x4fc];
    unsigned char copsPoll;
};

int GPhoneTask_Add(void *l, void *job, unsigned int arg, unsigned int delay, unsigned int timeout) __asm__("FUN_08163438");

void Psc_CopsPollDone(struct Psc *d, unsigned int n) __asm__("FUN_0818112c");

void Psc_CopsPollDone(struct Psc *d, unsigned int n)
{
    unsigned int delay = 15000;

    if (n > 1)
        delay = 500;
    if (d->copsPoll == 1)
        GPhoneTask_Add(d->tasks, d->job, 10, delay, 2000);
}
