/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneJob;

struct Hfp10 {
    char pad0[0xa4];
    char task[0x328 - 0xa4];
    char job2[0x348 - 0x328];
    int retries;
    char pad34c[0x364 - 0x34c];
    void *handler;
};

int GPhoneTask_GetCurrent(void *l, struct GPhoneJob **out) __asm__("FUN_08163820");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Finish(struct GPhoneJob *j, int result, unsigned int delay) __asm__("FUN_08167340");

void Hfp10_UrcOk(struct Hfp10 *h, char **line, int *status) __asm__("FUN_081733ac");

void Hfp10_UrcOk(struct Hfp10 *h, char **line, int *status)
{
    struct GPhoneJob *cur;
    unsigned int delay = 100;

    GPhoneTask_GetCurrent(h->task, &cur);
    if (cur != 0) {
        if (GPhoneJob_GetState(h->job2) == 3)
            delay = 3000;
        GPhoneJob_Finish(cur, 0, delay);
        h->retries = 0;
    } else if (h->handler != (void *)Hfp10_UrcOk) {
        *status = 2;
    }
}
