/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneJob;

struct MdsCall {
    int f0;
    int type;
};

struct Mds {
    char pad0[0x10];
    struct MdsCall call;
    char pad18[0x98 - 0x18];
    int f98;
    char pad9c[0x208 - 0x9c];
    char task[0x3b4 - 0x208];
    char job2[0x3d4 - 0x3b4];
    int retries;
    char job3[4];
};

int GPhoneTask_GetCurrent(void *l, struct GPhoneJob **out) __asm__("FUN_08163820");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Finish(struct GPhoneJob *j, int result, unsigned int delay) __asm__("FUN_08167340");

void Mds_UrcOk(struct Mds *h, char **line, int *status) __asm__("FUN_0817b900");

void Mds_UrcOk(struct Mds *h, char **line, int *status)
{
    struct MdsCall *c = 0;
    struct GPhoneJob *cur;
    unsigned int delay = 100;

    h->f98 = 0;
    GPhoneTask_GetCurrent(h->task, &cur);
    if (cur != 0) {
        if (GPhoneJob_GetState(h->job2) == 3)
            delay = 3000;
        else if (GPhoneJob_GetState(h->job3) == 3)
            c = &h->call;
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
        h->retries = 0;
    } else {
        *status = 2;
    }
}
