/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Hfp {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x10 - 0x8];
    int code;
    char pad14[0x244 - 0x14];
    char job[0x380 - 0x244];
    char ind[4];
};

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
void Hfp_UrcOk(struct Hfp *h, char **line, int *status) __asm__("FUN_08170978");
int GPhoneSrv_SelectLine(struct GPhoneSrv *d, unsigned int sel) __asm__("FUN_0815bae8");
int GPhoneInd_AtStart(void *ind) __asm__("FUN_08167850");

void Hfp_UrcNoDialtone(struct Hfp *h, char **line, int *status) __asm__("FUN_08170b94");

void Hfp_UrcNoDialtone(struct Hfp *h, char **line, int *status)
{
    if (GPhoneJob_GetState(h->job) == 3 && h->code == 10)
        Hfp_UrcOk(h, line, status);
    GPhoneSrv_SelectLine(h->srv, 3);
    GPhoneInd_AtStart(h->ind);
}
