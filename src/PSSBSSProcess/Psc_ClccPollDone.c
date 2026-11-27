/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Psc {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x1cc - 0x8];
    char tasks[0x4cc - 0x1cc];
    char job[0x4d8 - 0x4cc];
    int lineSeen[8];
    unsigned int activity;
};

int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");
int GPhoneSrv_SyncLines(struct GPhoneSrv *d) __asm__("FUN_0815bbd8");
int GPhoneSrv_GetState(struct GPhoneSrv *d) __asm__("FUN_0815b32c");
int GPhoneTask_Add(void *l, void *job, unsigned int arg, unsigned int delay, unsigned int timeout) __asm__("FUN_08163438");

void Psc_ClccPollDone(struct Psc *d, unsigned int status) __asm__("FUN_08181054");

void Psc_ClccPollDone(struct Psc *d, unsigned int status)
{
    int n = 0;
    unsigned int delay = 30000;
    int i;
    int st;

    if (status <= 1) {
        for (i = 0; i < 7; i++) {
            if (d->lineSeen[i + 1] == 0)
                GPhoneSrv_SetLineState(d->srv, i + 1, 0);
            else
                n++;
        }
        GPhoneSrv_SyncLines(d->srv);
    }
    st = GPhoneSrv_GetState(d->srv);
    if (status != 0 && st == 2)
        delay = 500;
    else if (n != 0 || d->activity != 0)
        delay = 1000;
    GPhoneTask_Add(d->tasks, d->job, 50, delay, 2000);
    for (i = 1; i < 8; i++)
        d->lineSeen[i] = 0;
}
