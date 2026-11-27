/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhone {
    char pad00[0xeec];
    const char *instance;
};

int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int sPhone_AppendEvDriverError(void *gcf, struct sPhone *p) __asm__("FUN_081377e4");

extern const char id_instance[] __asm__("s_0832df10");

int sPhone_AppendEvDriverError(void *gcf, struct sPhone *p)
{
    int ret = 0;

    if (gcf == 0)
        ret = 2;
    else if (p == 0)
        ret = 2;
    else if (GCFStruct_AppendStringFV(gcf, id_instance, p->instance) != 0)
        ret = 1;
    return ret;
}
