/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneJobSlot {
    int f0;
    int f4;
    char *cmd;
    char pad[32 - 12];
};

struct AC75 {
    char pad0[0x18];
    struct GPhoneSrv *srv;
    char pad1c[0x250 - 0x1c];
    unsigned char flags[4];
    char pad254[0x66c - 0x254];
    struct GPhoneJobSlot job[2];
    char pad6ac[0xb98 - 0x6ac];
    unsigned int line;
    char padb9c[0xebc - 0xb9c];
    char ring[4];
};

extern char s_08355d14[] __asm__("s_08355d14");

int GPhoneSrv_SelectLine(struct GPhoneSrv *d, unsigned int sel) __asm__("FUN_0815bae8");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void AC75_UrcError(struct AC75 *d, char **line, int *status, int idx) __asm__("FUN_0816cb74");
int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534");
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");

void AC75_UrcNoCarrier(struct AC75 *d, char **line, int *status, int idx) __asm__("FUN_0816cfb4");

void AC75_UrcNoCarrier(struct AC75 *d, char **line, int *status, int idx)
{
    GPhoneSrv_SelectLine(d->srv, 2);
    FUN_081a240c(d->ring);
    if (GPhoneJob_GetState(&d->job[idx]) == 3 && StarRec_PAL_strcmp(d->job[idx].cmd, s_08355d14) == 0)
        AC75_UrcError(d, line, status, idx);
    if (GPhoneFlags_TestBit(d->flags, 19) == 0)
        GPhoneSrv_SetLineState(d->srv, d->line, 0);
}
