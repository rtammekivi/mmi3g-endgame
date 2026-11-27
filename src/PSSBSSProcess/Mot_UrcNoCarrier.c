/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Mot {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x10 - 0x8];
    int type;
    char pad14[0x94 - 0x14];
    unsigned char flags[4];
    char pad98[0x248 - 0x98];
    char job3[0x250 - 0x248];
    char *cmd;
    char pad254[0x2cc - 0x254];
    unsigned int line;
    char pad2d0[0x4b4 - 0x2d0];
    char ring[4];
};

extern char s_ata[] __asm__("s_08358e38");

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void Mot_UrcOk(struct Mot *d, char **line, int *status) __asm__("FUN_08192378");
int GPhoneSrv_SelectLine(struct GPhoneSrv *d, unsigned int sel) __asm__("FUN_0815bae8");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");
int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534");
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");

void Mot_UrcNoCarrier(struct Mot *d, char **line, int *status) __asm__("FUN_081923f0");

void Mot_UrcNoCarrier(struct Mot *d, char **line, int *status)
{
    if (GPhoneJob_GetState(d->job3) == 3 && (d->type == 10 || StarRec_PAL_strcmp(d->cmd, s_ata) == 0))
        Mot_UrcOk(d, line, status);
    GPhoneSrv_SelectLine(d->srv, 2);
    FUN_081a240c(d->ring);
    if (GPhoneFlags_TestBit(d->flags, 19) == 0)
        GPhoneSrv_SetLineState(d->srv, d->line, 0);
}
