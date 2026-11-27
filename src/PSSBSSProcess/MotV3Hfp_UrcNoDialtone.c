/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct MotV3Hfp {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x10 - 0x8];
    int type;
    char pad14[0x248 - 0x14];
    char job3[0x250 - 0x248];
    char *cmd;
    char pad254[0x380 - 0x254];
    char ring[4];
};

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
void MotV3Hfp_UrcOk(struct MotV3Hfp *d, char **line, int *status) __asm__("FUN_0818f8b0");
int GPhoneSrv_SelectLine(struct GPhoneSrv *d, unsigned int sel) __asm__("FUN_0815bae8");
int GPhoneInd_AtStart(void *ind) __asm__("FUN_08167850");

void MotV3Hfp_UrcNoDialtone(struct MotV3Hfp *d, char **line, int *status) __asm__("FUN_0818fc40");

void MotV3Hfp_UrcNoDialtone(struct MotV3Hfp *d, char **line, int *status)
{
    if (GPhoneJob_GetState(d->job3) == 3 && d->type == 10)
        MotV3Hfp_UrcOk(d, line, status);
    GPhoneSrv_SelectLine(d->srv, 3);
    GPhoneInd_AtStart(d->ring);
}
