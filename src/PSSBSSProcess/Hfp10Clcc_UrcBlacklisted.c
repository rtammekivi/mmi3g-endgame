/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Hfp10Clcc {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x10 - 0x8];
    int code;
    char pad14[0x24c - 0x14];
    char job[0x588 - 0x24c];
    char ring[4];
};

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
void Hfp10Clcc_UrcOk(struct Hfp10Clcc *h, char **line, int *status) __asm__("FUN_08198854");
int GPhoneSrv_SelectLine(struct GPhoneSrv *d, unsigned int sel) __asm__("FUN_0815bae8");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");

void Hfp10Clcc_UrcBlacklisted(struct Hfp10Clcc *h, char **line, int *status) __asm__("FUN_08198978");

void Hfp10Clcc_UrcBlacklisted(struct Hfp10Clcc *h, char **line, int *status)
{
    if (GPhoneJob_GetState(h->job) == 3 && h->code == 10)
        Hfp10Clcc_UrcOk(h, line, status);
    GPhoneSrv_SelectLine(h->srv, 6);
    FUN_081a240c(h->ring);
}
