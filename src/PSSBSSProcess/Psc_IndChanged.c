/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Psc {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x1cc - 0x8];
    char tasks[0x4cc - 0x1cc];
    char indJob[0x560 - 0x4cc];
    char clccJob[0x584 - 0x560];
    char cindJob[4];
};

int GPhoneTask_Trigger(void *l, void *job) __asm__("FUN_08163862");
void Psc_SendParam(struct Psc *d, unsigned int type) __asm__("FUN_08180b98") __attribute__((nothrow));
int GPhoneSrv_SetAudio(struct GPhoneSrv *s, int on) __asm__("FUN_0815ad48");

void Psc_IndChanged(struct Psc *d, unsigned int ind, int value, int on) __asm__("FUN_08180c34");

void Psc_IndChanged(struct Psc *d, unsigned int ind, int value, int on)
{
    switch (ind) {
    case 0:
    case 1:
        GPhoneTask_Trigger(d->tasks, d->indJob);
        break;
    case 5:
        Psc_SendParam(d, 21);
        break;
    case 7:
    case 8:
        GPhoneTask_Trigger(d->tasks, d->clccJob);
        GPhoneTask_Trigger(d->tasks, d->cindJob);
        break;
    case 3:
    case 4:
        GPhoneTask_Trigger(d->tasks, d->clccJob);
        GPhoneTask_Trigger(d->tasks, d->cindJob);
        break;
    case 11:
        GPhoneSrv_SetAudio(d->srv, on != 0);
        break;
    }
}
