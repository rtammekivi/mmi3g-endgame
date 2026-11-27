/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct AppleIphone {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x10 - 0x8];
    int code;
    char pad14[0x24c - 0x14];
    char job[0x564 - 0x24c];
    char ind[4];
};

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
void AppleIphone_UrcOk(struct AppleIphone *h, char **line, int *status) __asm__("FUN_0819e240");
int GPhoneSrv_SelectLine(struct GPhoneSrv *d, unsigned int sel) __asm__("FUN_0815bae8");
int GPhoneInd_AtStart(void *ind) __asm__("FUN_081a240c");

void AppleIphone_UrcNoDialtone(struct AppleIphone *h, char **line, int *status) __asm__("FUN_0819e6d4");

void AppleIphone_UrcNoDialtone(struct AppleIphone *h, char **line, int *status)
{
    if (GPhoneJob_GetState(h->job) == 3 && h->code == 10)
        AppleIphone_UrcOk(h, line, status);
    GPhoneSrv_SelectLine(h->srv, 3);
    GPhoneInd_AtStart(h->ind);
}
