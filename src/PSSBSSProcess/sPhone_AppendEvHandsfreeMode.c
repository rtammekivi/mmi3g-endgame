/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhone {
    char pad00[0xee4];
    const char *handsfreeMode;
};

int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int sPhone_AppendEvHandsfreeMode(void *gcf, struct sPhone *p) __asm__("FUN_08137c68");

extern const char id_mode[] __asm__("s_0831c054");

int sPhone_AppendEvHandsfreeMode(void *gcf, struct sPhone *p)
{
    int ret = 0;

    if (gcf == 0)
        ret = 2;
    else if (p == 0)
        ret = 2;
    else if (GCFStruct_AppendIdentFV(gcf, id_mode, p->handsfreeMode) != 0)
        ret = 1;
    return ret;
}
