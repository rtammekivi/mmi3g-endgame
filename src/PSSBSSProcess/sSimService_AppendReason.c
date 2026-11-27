/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");

extern const char str_reason[] __asm__("s_083508f0");

int sSimService_AppendReason(void *gcf, const char *reason) __asm__("FUN_08157784");

int sSimService_AppendReason(void *gcf, const char *reason)
{
    int ret = 0;

    if (gcf == 0)
        ret = 2;
    else if (reason == 0)
        ret = 2;
    else if (GCFStruct_AppendIdentFV(gcf, str_reason, reason) != 0)
        ret = 1;
    return ret;
}
