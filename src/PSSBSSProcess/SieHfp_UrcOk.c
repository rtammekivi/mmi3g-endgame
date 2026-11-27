/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneJob;

struct SieHfpCall {
    int f0;
    int type;
};

struct SieHfp {
    char pad0[0xc];
    struct SieHfpCall call;
    char pad14[0x94 - 0x14];
    struct SieHfpCall call2;
    char pad9c[0x120 - 0x9c];
    int f120;
    char task[0x2d0 - 0x124];
    char job3[0x354 - 0x2d0];
    char job4[0x3e8 - 0x354];
    char job2[0x408 - 0x3e8];
    int retries;
};

int GPhoneTask_GetCurrent(void *l, struct GPhoneJob **out) __asm__("FUN_08163820");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Finish(struct GPhoneJob *j, int result, unsigned int delay) __asm__("FUN_08167340");

void SieHfp_UrcOk(struct SieHfp *d, char **line, int *status) __asm__("FUN_0818a2f8");

void SieHfp_UrcOk(struct SieHfp *d, char **line, int *status)
{
    struct SieHfpCall *c = 0;
    struct GPhoneJob *cur;
    unsigned int delay = 100;

    d->f120 = 0;
    GPhoneTask_GetCurrent(d->task, &cur);
    if (cur != 0) {
        if (GPhoneJob_GetState(d->job2) == 3)
            delay = 3000;
        else if (GPhoneJob_GetState(d->job3) == 3)
            c = &d->call;
        else if (GPhoneJob_GetState(d->job4) == 3)
            c = &d->call2;
        if (c != 0) {
            switch (c->type) {
            case 10:
            case 11:
            case 15:
            case 16:
            case 29:
            case 30:
            case 31:
            case 32:
            case 33:
            case 34:
                delay = 250;
                break;
            }
        }
        GPhoneJob_Finish(cur, 0, delay);
        d->retries = 0;
    } else {
        *status = 2;
    }
}
