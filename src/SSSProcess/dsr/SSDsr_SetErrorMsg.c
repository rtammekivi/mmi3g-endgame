/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
struct SSDsr {
    int f0[28];
    void *errorMsg;
};

extern char s_08166660[];

int dynstring_reset(void *ds);
int dynstring_append(void *ds, const char *fmt, ...);
int SSDsr_SetErrorMsg(struct SSDsr *dsr, const char *prefix, const char *msg) __asm__("FUN_080e6480");

int SSDsr_SetErrorMsg(struct SSDsr *handle, const char *prefix, const char *msg)
{
    struct SSDsr *dsr;

    if (handle == 0)
        return 0;
    dsr = handle;
    if (dynstring_reset(dsr->errorMsg) != 0)
        return 0;
    if (dynstring_append(dsr->errorMsg, s_08166660) != 0)
        return 0;
    if (dynstring_reset(dsr->errorMsg) != 0)
        return 0;
    if (prefix != 0) {
        if (dynstring_append(dsr->errorMsg, prefix) != 0)
            return 0;
    }
    if (msg != 0) {
        if (dynstring_append(dsr->errorMsg, msg) != 0)
            return 0;
    }
    return 1;
}
