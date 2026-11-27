/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;
struct GPhoneJob;

struct Mot {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x98 - 0x8];
    int f98;
    char task[0x2d8 - 0x9c];
    char job2[0x2f8 - 0x2d8];
    int retries;
    char pad2fc[0x6d4 - 0x2fc];
    char pin[4];
};

int GPhoneSrv_GetState(struct GPhoneSrv *d) __asm__("FUN_0815b32c");
int FUN_081a3070(void *p) __asm__("FUN_081a3070");
int GPhoneTask_GetCurrent(void *l, struct GPhoneJob **out) __asm__("FUN_08163820");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Finish(struct GPhoneJob *j, int result, unsigned int delay) __asm__("FUN_08167340");

void Mot_UrcError(struct Mot *d, char **line, int *status) __asm__("FUN_0819213c");

void Mot_UrcError(struct Mot *d, char **line, int *status)
{
    struct GPhoneJob *cur;
    unsigned int delay = 100;

    if (GPhoneSrv_GetState(d->srv) == 2)
        FUN_081a3070(d->pin);
    d->f98 = 0;
    GPhoneTask_GetCurrent(d->task, &cur);
    if (cur != 0) {
        if (GPhoneJob_GetState(d->job2) == 3)
            delay = 3000;
        GPhoneJob_Finish(cur, 1, delay);
        d->retries = 0;
    } else {
        *status = 2;
    }
}
