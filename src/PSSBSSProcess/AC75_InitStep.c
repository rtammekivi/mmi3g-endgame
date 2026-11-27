/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct AC75 {
    char pad0[0x18];
    struct GPhoneSrv *srv;
    char pad1c[0x254 - 0x1c];
    unsigned int f254_0 : 10;
    unsigned int noCsim : 1;
    unsigned int : 21;
    char pad258[0x5dc - 0x258];
    char initAt[0x61c - 0x5dc];
    char **initCmd;
    char pad620[0xd98 - 0x620];
    char tmrD98[0xebc - 0xd98];
    char slcc[0x1064 - 0xebc];
    char cpas[0x10a0 - 0x1064];
    char t10a0[0x111c - 0x10a0];
    char ring[0x1154 - 0x111c];
    char r1154[0x1b08 - 0x1154];
    char ceer1[0x1b44 - 0x1b08];
    char ceer2[4];
};

extern char *ac75_init_cmds[] __asm__("d_083a0907+74337");
extern char s_0835575c[] __asm__("s_0835575c");
extern char s_08355768[] __asm__("s_08355768");
extern char s_08355774[] __asm__("s_08355774");

int GPhoneSrv_GetSimState(struct GPhoneSrv *d) __asm__("FUN_0815b3aa");
int GPhoneSrv_SetSimState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c694");
int FUN_081672e4(void *t, char *cmd, int a, int b, int c, void (*cb)(struct AC75 *), struct AC75 *d) __asm__("FUN_081672e4");
int FUN_0816782c(void *t, int a, int b, int c) __asm__("FUN_0816782c");
int FUN_081a23e0(void *t, int a, int b, int c, char *cmd) __asm__("FUN_081a23e0");
void FUN_08167ca0(void *t, int a, int b, int c, char *cmd) __asm__("FUN_08167ca0");
int FUN_081a3048(void *t, int a, int b, int c) __asm__("FUN_081a3048");
int FUN_081a3538(void *t, int a) __asm__("FUN_081a3538");
int FUN_081a3800(void *t, int a) __asm__("FUN_081a3800");

void AC75_InitStep(struct AC75 *d) __asm__("FUN_081685cc");

void AC75_InitStep(struct AC75 *d)
{
    char *cmd;

    if (*d->initCmd != 0) {
        cmd = *d->initCmd;
        if (d->initCmd == ac75_init_cmds && GPhoneSrv_GetSimState(d->srv) == 1)
            GPhoneSrv_SetSimState(d->srv, 4);
        if (FUN_081672e4(d->initAt, cmd, 1000, 0, 3000, AC75_InitStep, d) == 0)
            d->initCmd++;
    } else if (GPhoneSrv_GetSimState(d->srv) == 4) {
        GPhoneSrv_SetSimState(d->srv, 5);
        FUN_0816782c(d->tmrD98, 0, 400, 3000);
        if (d->noCsim)
            FUN_081a23e0(d->slcc, 1, 300, 7000, s_0835575c);
        else
            FUN_081a23e0(d->slcc, 1, 300, 5000, s_0835575c);
        FUN_08167ca0(d->cpas, 1, 300, 3000, s_08355768);
        FUN_081a3048(d->t10a0, 0, 150, 3000);
        FUN_081a3538(d->ring, 0);
        FUN_081a3800(d->r1154, 0);
        FUN_08167ca0(d->ceer1, 1, 1, 3000, s_08355774);
        FUN_08167ca0(d->ceer2, 1, 151, 3000, s_08355774);
    }
}
