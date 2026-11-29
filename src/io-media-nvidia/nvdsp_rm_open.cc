/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: devctl=0x08045690 open=0x08045d38 delay=0x08045a8c fprintf=0x0804557c __get_errno_ptr=0x08045684 _Stderr=0x08380678 */
extern "C" int devctl(int fd, int cmd, void *data, int n, int *info);
extern "C" int open(const char *path, int flags, ...);
extern "C" unsigned int delay(unsigned int ms);
extern "C" int fprintf(void *f, const char *fmt, ...);
extern "C" int *__get_errno_ptr(void) __attribute__((__const__));
extern char _Stderr[];
extern const char s_finished[] __asm__("s_082b4ad0");
extern const char s_rm_dev[] __asm__("s_082b4aec");
extern const char s_wait[] __asm__("s_082b4afc");

extern int nvdsp_finished_fd __asm__("nvdsp_finished_fd");
extern int nvdsp_rm_fd __asm__("nvdsp_rm_fd");
extern char nvdsp_rm_info[] __asm__("d_08382210");
__asm__(".set nvdsp_finished_fd, d_082c53a3 + 0x1d5\n\t.set nvdsp_rm_fd, d_082c53a3 + 0x1d1");

int nvdsp_rm_open(void) __asm__("FUN_08158320");
int nvdsp_rm_open(void)
{
    nvdsp_finished_fd = open(s_finished, 2);
    if (nvdsp_finished_fd < 0) {
        if (*__get_errno_ptr() == 2) {
            fprintf(_Stderr, s_wait, s_finished);
            int i = 0;
            while (nvdsp_finished_fd < 0) {
                delay(10);
                i++;
                nvdsp_finished_fd = open(s_finished, 2);
                if (i > 99)
                    break;
            }
        }
        if (nvdsp_finished_fd < 0)
            goto fail;
    }
    nvdsp_rm_fd = open(s_rm_dev, 2);
    if (nvdsp_rm_fd < 0)
        goto fail;
    if (devctl(nvdsp_rm_fd, 0xc038050a, nvdsp_rm_info, 56, 0) < 0)
        goto fail;
    return 1;
fail:
    return 0;
}
