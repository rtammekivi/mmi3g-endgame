/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
const char *sNetAccess_NADStatusToString(const unsigned int *state) __asm__("FUN_0814bc68");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");

extern const char str_status[] __asm__("s_08349a2c");

int sNetAccess_ComposeNADStatus(void *gcf, const unsigned int *status) __asm__("FUN_08151ae8");

int sNetAccess_ComposeNADStatus(void *gcf, const unsigned int *status)
{
    int ret = 0;

    if (gcf == 0)
        ret = 2;
    else if (status == 0)
        ret = 2;
    else if (GCFStruct_AppendIdentFV(gcf, str_status, sNetAccess_NADStatusToString(status)) != 0)
        ret = 1;
    return ret;
}
