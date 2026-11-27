/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Iphone {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x10 - 0x8];
    int code;
    char pad14[0x248 - 0x14];
    char job[0x3d4 - 0x248];
    char ind[4];
};

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
void Iphone_UrcOk(struct Iphone *h, char **line, int *status) __asm__("FUN_0819b4cc");
int GPhoneSrv_SelectLine(struct GPhoneSrv *d, unsigned int sel) __asm__("FUN_0815bae8");
int GPhoneInd_AtStart(void *ind) __asm__("FUN_08167850");

void Iphone_UrcNoDialtone(struct Iphone *h, char **line, int *status) __asm__("FUN_0819b704");

void Iphone_UrcNoDialtone(struct Iphone *h, char **line, int *status)
{
    if (GPhoneJob_GetState(h->job) == 3 && h->code == 10)
        Iphone_UrcOk(h, line, status);
    GPhoneSrv_SelectLine(h->srv, 3);
    GPhoneInd_AtStart(h->ind);
}
