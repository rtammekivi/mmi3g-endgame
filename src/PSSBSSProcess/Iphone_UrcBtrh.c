/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneSrvLine {
    int state;
    char pad4[0x16c - 4];
};

struct Iphone {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x10 - 0x8];
    unsigned int code;
    char pad14[0x94 - 0x14];
    char pad94[0x248 - 0x94];
    char job[0x3d4 - 0x248];
    char ind[4];
};

int GPhoneParse_UInt(char **p, int *status, unsigned int *out, char c) __asm__("FUN_08163a84");
int GPhoneSrv_GetCalls(struct GPhoneSrv *d, struct GPhoneSrvLine **out) __asm__("FUN_0815b9e2");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneSrv_SetLineId(struct GPhoneSrv *d, int id) __asm__("FUN_0815c3e8");
int GPhoneInd_AtStart(void *ind) __asm__("FUN_08167850");

void Iphone_UrcBtrh(struct Iphone *h, char **line, int *status) __asm__("FUN_0819ae74");

void Iphone_UrcBtrh(struct Iphone *h, char **line, int *status)
{
    unsigned int n = 0;
    struct GPhoneSrvLine *calls;
    unsigned int id = 0;
    int found = 1;
    int i;

    GPhoneParse_UInt(line, status, &n, 0);
    if (*status == 1) {
        if (n <= 2) {
            GPhoneSrv_GetCalls(h->srv, &calls);
            if (GPhoneJob_GetState(h->job) == 3 && h->code - 12 <= 2)
                id = h->code;
            switch (n) {
            case 0:
                if (id == 0 || id == 12) {
                    for (i = 0; i <= 6; i++) {
                        if ((unsigned int)(calls[i].state - 5) <= 1) {
                            found = 0;
                            break;
                        }
                    }
                }
                if ((id == 0 || id == 12) && calls->state == 4 && found)
                    GPhoneSrv_SetLineId(h->srv, 1);
                break;
            case 1:
                GPhoneSrv_SetLineId(h->srv, 0);
                break;
            case 2:
                GPhoneSrv_SetLineId(h->srv, 0);
                break;
            }
        }
        if (id == 0)
            GPhoneInd_AtStart(h->ind);
    }
}
