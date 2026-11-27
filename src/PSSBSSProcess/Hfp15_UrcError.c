/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneJob;

struct Hfp15 {
    char pad0[0x98];
    int f98;
    char task[0x4d0 - 0x9c];
    char job2[0x4f0 - 0x4d0];
    int retries;
};

int GPhoneTask_GetCurrent(void *l, struct GPhoneJob **out) __asm__("FUN_08163820");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Finish(struct GPhoneJob *j, int result, unsigned int delay) __asm__("FUN_08167340");

void Hfp15_UrcError(struct Hfp15 *d, char **line, int *status) __asm__("FUN_0818d1dc");

void Hfp15_UrcError(struct Hfp15 *d, char **line, int *status)
{
    struct GPhoneJob *cur;
    unsigned int delay = 100;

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
