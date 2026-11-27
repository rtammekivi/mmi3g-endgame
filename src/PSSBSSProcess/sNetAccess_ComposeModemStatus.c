/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct NetAccessModemStatus {
    unsigned char status;
    int handle;
};

int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");

extern const char str_handle[] __asm__("s_083480c0");
extern const char str_status[] __asm__("s_08349a2c");

int sNetAccess_ComposeModemStatus(void *gcf, struct NetAccessModemStatus *st) __asm__("FUN_08151a8c");

int sNetAccess_ComposeModemStatus(void *gcf, struct NetAccessModemStatus *st)
{
    int ret = 0;

    if (gcf == 0)
        ret = 2;
    else if (st == 0)
        ret = 2;
    else if (GCFStruct_AppendIntFV(gcf, str_handle, st->handle) != 0
             || GCFStruct_AppendIntFV(gcf, str_status, st->status) != 0)
        ret = 1;
    return ret;
}
