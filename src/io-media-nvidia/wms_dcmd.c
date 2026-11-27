/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: AoLog=0x080453f0 devctl=0x08045690 */
extern const char msg_not_open[] __asm__("s_082a2a38");
extern const char msg_dcmd_failed[] __asm__("s_082a2a70");

void AoLog(int level, const char *fmt, ...);
int devctl(int fd, int dcmd, void *data, int size, int *info);

int wms_dcmd(int *fd, int dcmd, void *data, int size) __asm__("FUN_08088b60");

int wms_dcmd(int *fd, int dcmd, void *data, int size)
{
    int err = 0;

    if (*fd < 0) {
        AoLog(2, msg_not_open);
    } else {
        err = devctl(*fd, dcmd, data, size, (int *)err);
        if (err == 0)
            return 0;
        AoLog(2, msg_dcmd_failed, dcmd, err);
    }
    return -1;
}
