/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GsmSia {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x10 - 0x8];
    int code;
    char pad14[0x248 - 0x14];
    char job[0x52c - 0x248];
    char ind[4];
};

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
void GsmSia_UrcOk(struct GsmSia *h, char **line, int *status) __asm__("FUN_0817f608");
int GPhoneSrv_SelectLine(struct GPhoneSrv *d, unsigned int sel) __asm__("FUN_0815bae8");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");

void GsmSia_UrcBlacklisted(struct GsmSia *h, char **line, int *status) __asm__("FUN_0817f7a4");

void GsmSia_UrcBlacklisted(struct GsmSia *h, char **line, int *status)
{
    if (GPhoneJob_GetState(h->job) == 3 && h->code == 10)
        GsmSia_UrcOk(h, line, status);
    GPhoneSrv_SelectLine(h->srv, 6);
    FUN_081a240c(h->ind);
}
