/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Hfp15 {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x10 - 0x8];
    int type;
    char pad14[0x248 - 0x14];
    char job3[0x250 - 0x248];
    char *cmd;
    char pad254[0x6b0 - 0x254];
    char ring[4];
};

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
void Hfp15_UrcOk(struct Hfp15 *d, char **line, int *status) __asm__("FUN_0818d104");
int GPhoneSrv_SelectLine(struct GPhoneSrv *d, unsigned int sel) __asm__("FUN_0815bae8");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");

void Hfp15_UrcNoDialtone(struct Hfp15 *d, char **line, int *status) __asm__("FUN_0818d4cc");

void Hfp15_UrcNoDialtone(struct Hfp15 *d, char **line, int *status)
{
    if (GPhoneJob_GetState(d->job3) == 3 && d->type == 10)
        Hfp15_UrcOk(d, line, status);
    GPhoneSrv_SelectLine(d->srv, 3);
    FUN_081a240c(d->ring);
}
