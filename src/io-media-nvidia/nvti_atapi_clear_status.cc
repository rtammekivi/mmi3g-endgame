/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvtiAtapiQnx {
    void *vt;
    void *rvt;
    int ref;
    int fd;
    char path[0x114 - 16];
    void *mem;
    long mem_phys;
    int status;
    unsigned retry_timeout;
    void ClearStatus() __asm__("FUN_0817d140");
};

void NvtiAtapiQnx::ClearStatus()
{
    status = 0;
}
