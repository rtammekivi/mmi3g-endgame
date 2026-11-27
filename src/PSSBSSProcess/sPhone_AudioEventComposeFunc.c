/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhone {
    char pad00[0xee8];
    const char *audioMode;
};

int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int sPhone_AudioEventComposeFunc(void *gcf, struct sPhone *p) __asm__("FUN_0813c6a4");

extern const char id_mode[] __asm__("s_0831c054");

int sPhone_AudioEventComposeFunc(void *gcf, struct sPhone *p)
{
    int err = 0;

    if (gcf == 0)
        err = 2;
    else if (p == 0)
        err = 2;
    else if (GCFStruct_AppendIdentFV(gcf, id_mode, p->audioMode) != 0)
        err = 1;
    return err;
}
