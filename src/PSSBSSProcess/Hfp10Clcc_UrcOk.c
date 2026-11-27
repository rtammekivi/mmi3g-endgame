/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneJob;

struct Hfp10ClccCall {
    int f0;
    int type;
};

struct Hfp10Clcc;

typedef void (*Hfp10ClccUrc)(struct Hfp10Clcc *h, char **line, int *status);

struct Hfp10Clcc {
    char pad0[0xc];
    struct Hfp10ClccCall call;
    char pad14[0x9c - 0x14];
    int f9c;
    char task[0x24c - 0xa0];
    char job3[0x370 - 0x24c];
    char job2[0x390 - 0x370];
    int retries;
    char pad394[0x3b0 - 0x394];
    Hfp10ClccUrc urc;
};

int GPhoneTask_GetCurrent(void *l, struct GPhoneJob **out) __asm__("FUN_08163820");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Finish(struct GPhoneJob *j, int result, unsigned int delay) __asm__("FUN_08167340");

void Hfp10Clcc_UrcOk(struct Hfp10Clcc *h, char **line, int *status) __asm__("FUN_08198854");

void Hfp10Clcc_UrcOk(struct Hfp10Clcc *h, char **line, int *status)
{
    struct Hfp10ClccCall *c = 0;
    struct GPhoneJob *cur;
    unsigned int delay = 100;

    h->f9c = 0;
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
    } else if (h->urc != Hfp10Clcc_UrcOk) {
        *status = 2;
    }
}
