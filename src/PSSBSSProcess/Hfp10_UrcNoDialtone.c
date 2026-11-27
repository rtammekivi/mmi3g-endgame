/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Hfp10 {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x10 - 0x8];
    int code;
    char pad14[0x250 - 0x14];
    char job[0x418 - 0x250];
    char ind[4];
};

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
void Hfp10_UrcOk(struct Hfp10 *h, char **line, int *status) __asm__("FUN_081733ac");
int GPhoneSrv_SelectLine(struct GPhoneSrv *d, unsigned int sel) __asm__("FUN_0815bae8");
int GPhoneInd_AtStart(void *ind) __asm__("FUN_08167850");

void Hfp10_UrcNoDialtone(struct Hfp10 *h, char **line, int *status) __asm__("FUN_081735f4");

void Hfp10_UrcNoDialtone(struct Hfp10 *h, char **line, int *status)
{
    if (GPhoneJob_GetState(h->job) == 3 && h->code == 10)
        Hfp10_UrcOk(h, line, status);
    GPhoneSrv_SelectLine(h->srv, 3);
    GPhoneInd_AtStart(h->ind);
}
