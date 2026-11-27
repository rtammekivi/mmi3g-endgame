/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneSrvLine {
    int state;
    char pad4[0x16c - 4];
};

struct AppleIphone {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x10 - 0x8];
    unsigned int code;
    char pad14[0x94 - 0x14];
    unsigned char flags[0x24c - 0x94];
    char job[0x564 - 0x24c];
    char timer[4];
};

int GPhoneParse_UInt(char **p, int *status, unsigned int *out, char c) __asm__("FUN_08163a84");
int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534");
int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v) __asm__("FUN_081674ac");
int GPhoneSrv_GetCalls(struct GPhoneSrv *d, struct GPhoneSrvLine **out) __asm__("FUN_0815b9e2");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneSrv_SetLineId(struct GPhoneSrv *d, int id) __asm__("FUN_0815c3e8");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");

void AppleIphone_UrcBtrh(struct AppleIphone *h, char **line, int *status) __asm__("FUN_0819d594");

void AppleIphone_UrcBtrh(struct AppleIphone *h, char **line, int *status)
{
    unsigned int n = 0;
    struct GPhoneSrvLine *calls;
    unsigned int id = 0;
    int found = 1;
    int i;

    GPhoneParse_UInt(line, status, &n, 0);
    if (*status == 1) {
        if (GPhoneFlags_TestBit(h->flags, 23) == 0)
            GPhoneFlags_SetBit(h->flags, 23, 1);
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
            FUN_081a240c(h->timer);
    }
}
