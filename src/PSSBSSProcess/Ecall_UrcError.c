/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneJob;

struct Ecall {
    char pad0[0x1c8];
    int err;
    char task[0x688 - 0x1cc];
    char job[0x6a8 - 0x688];
    int pending;
};

int GPhoneTask_GetCurrent(void *l, struct GPhoneJob **out) __asm__("FUN_08163820");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Finish(struct GPhoneJob *j, int result, unsigned int delay) __asm__("FUN_08167340");

void Ecall_UrcError(struct Ecall *h, char **line, int *status) __asm__("FUN_081a096c");

void Ecall_UrcError(struct Ecall *h, char **line, int *status)
{
    struct GPhoneJob *cur;
    unsigned int delay = 100;

    h->err = 0;
    GPhoneTask_GetCurrent(h->task, &cur);
    if (cur != 0) {
        if (GPhoneJob_GetState(h->job) == 3) {
            delay = 3000;
            if (h->pending == 0)
                delay = 1000;
        }
        GPhoneJob_Finish(cur, 1, delay);
        h->pending = 0;
    } else
        *status = 2;
}
