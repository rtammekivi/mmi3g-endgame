/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct AC75 {
    char pad0[0x18];
    struct GPhoneSrv *srv;
    char pad1c[0x648 - 0x1c];
    char postJob[0x668 - 0x648];
    char **postCmd;
    char pad66c[0xd98 - 0x66c];
    char tmrD98[0x118c - 0xd98];
    char f118c[4];
};

extern char *ac75_post_cmds[] __asm__("d_083a0907+74261");

int FUN_081a414c(void *p) __asm__("FUN_081a414c");
int GPhoneSrv_SetParam17(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815aee0");
int FUN_08167850(void *p) __asm__("FUN_08167850");
int FUN_081672e4(void *t, char *cmd, int a, int b, int c, void (*cb)(struct AC75 *), struct AC75 *d) __asm__("FUN_081672e4");
void AC75_PostInitStep(struct AC75 *d) __asm__("FUN_081688d8");

void AC75_StartPostInit(struct AC75 *d) __asm__("FUN_0816828c");

void AC75_StartPostInit(struct AC75 *d)
{
    FUN_081a414c(d->f118c);
    GPhoneSrv_SetParam17(d->srv, 3);
    FUN_08167850(d->tmrD98);
    d->postCmd = ac75_post_cmds;
    if (FUN_081672e4(d->postJob, *d->postCmd, 1000, 0, 3000, AC75_PostInitStep, d) == 0)
        d->postCmd++;
}
