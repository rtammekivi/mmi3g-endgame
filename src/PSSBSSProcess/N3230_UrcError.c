/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneJob;

struct N3230 {
    char pad0[0x98];
    char task[0x2d4 - 0x98];
    int err;
    char job2[0x2f8 - 0x2d8];
    int retries;
};

int GPhoneTask_GetCurrent(void *l, struct GPhoneJob **out) __asm__("FUN_08163820");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Finish(struct GPhoneJob *j, int result, unsigned int delay) __asm__("FUN_08167340");

void N3230_UrcError(struct N3230 *h, char **line, int *status) __asm__("FUN_0817582c");

void N3230_UrcError(struct N3230 *h, char **line, int *status)
{
    struct GPhoneJob *cur;
    unsigned int delay = 100;

    h->err = 0;
    GPhoneTask_GetCurrent(h->task, &cur);
    if (cur != 0) {
        if (GPhoneJob_GetState(h->job2) == 3)
            delay = 3000;
        GPhoneJob_Finish(cur, 1, delay);
        h->retries = 0;
    } else {
        *status = 2;
    }
}
