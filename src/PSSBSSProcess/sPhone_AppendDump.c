/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int sPhone_AppendDump(void *gcf, const char *dump) __asm__("FUN_081377a8");

extern const char id_dump[] __asm__("s_0832df08");

int sPhone_AppendDump(void *gcf, const char *dump)
{
    int ret = 0;

    if (gcf == 0)
        ret = 2;
    else if (dump == 0)
        ret = 2;
    else if (GCFStruct_AppendStringFV(gcf, id_dump, dump) != 0)
        ret = 1;
    return ret;
}
