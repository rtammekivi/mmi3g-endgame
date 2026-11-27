/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Psc {
    char pad0[0x120];
    char ind[0x1cc - 0x120];
    char tasks[0x570 - 0x1cc];
    char job[0x10d3 - 0x570];
    unsigned char indPoll;
};

int GPhoneIndTab_GetValue(void *t, unsigned int n, int *v) __asm__("FUN_081a1c46");
int GPhoneTask_Add(void *l, void *job, unsigned int arg, unsigned int delay, unsigned int timeout) __asm__("FUN_08163438");

void Psc_IndPollDone(struct Psc *d, unsigned int status) __asm__("FUN_081817d4");

void Psc_IndPollDone(struct Psc *d, unsigned int status)
{
    unsigned int delay = 3000;
    int v = 0;

    if (status == 0)
        GPhoneIndTab_GetValue(d->ind, 1, &v);
    if (d->indPoll == 1)
        GPhoneTask_Add(d->tasks, d->job, 10, delay, delay);
}
