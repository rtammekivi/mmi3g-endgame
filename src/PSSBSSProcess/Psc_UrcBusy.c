/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Psc {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x1cc - 0x8];
    char tasks[0x4cc - 0x1cc];
    char job4cc[4];
};

int GPhoneSrv_SelectLine(struct GPhoneSrv *d, unsigned int sel) __asm__("FUN_0815bae8");
int GPhoneTask_Trigger(void *l, void *job) __asm__("FUN_08163862");

void Psc_UrcBusy(struct Psc *d, char **p, int *status) __asm__("FUN_0818395c");

void Psc_UrcBusy(struct Psc *d, char **p, int *status)
{
    GPhoneSrv_SelectLine(d->srv, 1);
    GPhoneTask_Trigger(d->tasks, d->job4cc);
}
