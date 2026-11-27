/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct N3230 {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x10 - 0x8];
    int code;
    char pad14[0x244 - 0x14];
    char job[0x4b4 - 0x244];
    char clcc[4];
};

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
void N3230_UrcOk(struct N3230 *h, char **line, int *status) __asm__("FUN_08175750");
int GPhoneSrv_SelectLine(struct GPhoneSrv *d, unsigned int sel) __asm__("FUN_0815bae8");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");

void N3230_UrcNoDialtone(struct N3230 *h, char **line, int *status) __asm__("FUN_08175aa0");

void N3230_UrcNoDialtone(struct N3230 *h, char **line, int *status)
{
    if (GPhoneJob_GetState(h->job) == 3 && h->code == 10)
        N3230_UrcOk(h, line, status);
    GPhoneSrv_SelectLine(h->srv, 3);
    FUN_081a240c(h->clcc);
}
