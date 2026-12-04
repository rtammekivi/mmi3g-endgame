/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct PscAtJob {
    void *list;
    const char *cmd;
    void (*cb)(void *d, unsigned int status);
};

struct PscSeq {
    char pad0[0x1c];
    unsigned int state;
};

struct Psc {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x1cc - 0x8];
    char tasks[0x37c - 0x1cc];
    struct PscSeq seq;
    char pad39c[0x540 - 0x39c];
    struct PscAtJob job;
    char pad54c[0x10db - 0x54c];
    unsigned char cpbsPoll;
};

extern const char s_cpbs[] __asm__("s_08357948");

int GPhoneSrv_SetParam17(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815aee0");
int GPhoneTask_Add(void *l, void *job, unsigned int arg, unsigned int delay, unsigned int timeout) __asm__("FUN_08163438");

void Psc_CpbsPollDone(struct Psc *d, unsigned int status) __asm__("FUN_08181178");

void Psc_CpbsPollDone(struct Psc *d, unsigned int status)
{
    struct PscSeq *s = &d->seq;
    unsigned int delay = 5000;

    switch (s->state) {
    case 0:
        if (status == 0) {
            s->state = 1;
            delay = 0;
            d->job.cmd = s_cpbs;
            __asm__ ("" : "+r" (d));
        }
        break;
    case 1:
        if (status == 0) {
            GPhoneSrv_SetParam17(d->srv, 3);
            return;
        }
        break;
    default:
        return;
    }
    if (d->cpbsPoll == 1)
        GPhoneTask_Add(d->tasks, &d->job, 1, delay, 2000);
}
