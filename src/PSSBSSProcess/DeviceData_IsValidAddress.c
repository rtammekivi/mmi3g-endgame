/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int DeviceData_IsValidAddress(const char *addr) __asm__("FUN_0807b89c");

int DeviceData_IsValidAddress(const char *addr)
{
    int ret = 0;

    if (addr && StarRec_PAL_strlen(addr) && StarRec_PAL_strcmp(addr, "00:00:00:00:00:00"))
        ret = 1;
    return ret;
}
