/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-if-conversion */
/* asmtree-syms: fprintf=0x0804557c _Stderr=0x08380678 open=0x08045d38 devctl=0x08045690 fwrite=0x08045c0c __get_errno_ptr=0x08045684 strerror=0x080450b4 delay=0x08045a8c */
extern "C" int fprintf(void *f, const char *fmt, ...);
extern "C" int open(const char *path, int flags, ...);
extern "C" int devctl(int fd, int cmd, void *data, int n, int *info);
extern "C" unsigned int fwrite(const void *p, unsigned int sz, unsigned int n, void *f);
extern "C" int *__get_errno_ptr(void);
extern "C" char *strerror(int e);
extern "C" unsigned int delay(unsigned int ms);
extern char _Stderr[];
extern const char s_finished[] __asm__("s_082b4e88");
extern const char s_ctl_dev[] __asm__("s_082b4ea8");
extern const char s_api_mismatch[] __asm__("s_082b4eb8");
extern const char s_too_old[] __asm__("s_082b4f04");
extern const char s_open_fail[] __asm__("s_082b4f5c");
extern const char s_perm[] __asm__("s_082b4f90");
extern const char s_waiting[] __asm__("s_082b4fdc");
extern int nvrm_ctl_fd __asm__("d_08374fc0");
extern int nvrm_fin_fd __asm__("d_08374fc4");

struct nvrm_card {
    int flags;
    int a;
    int b;
    int x0c;
    int c;
    char pad14[36];
};

struct nvrm_version {
    unsigned long long a;
    unsigned long long b;
    int c;
};

extern nvrm_card nvrm_cards[] __asm__("d_08382300");

int nvrm_open(void) __asm__("FUN_0815bda0");
int nvrm_open(void)
{
    nvrm_fin_fd = open(s_finished, 2);
    if (nvrm_fin_fd < 0) {
        if (*__get_errno_ptr() == 2) {
            fprintf(_Stderr, s_waiting, s_finished);
            int i = 0;
            while (nvrm_fin_fd < 0) {
                delay(100);
                i++;
                nvrm_fin_fd = open(s_finished, 2);
                if (i > 49)
                    break;
            }
            if (nvrm_fin_fd < 0)
                return 0;
        }
    }
    nvrm_ctl_fd = open(s_ctl_dev, 2);
    if (nvrm_ctl_fd < 0) {
        int *e = __get_errno_ptr();
        fprintf(_Stderr, s_open_fail, s_ctl_dev, strerror(*e));
        if (*e == 13)
            fprintf(_Stderr, s_perm, s_ctl_dev);
        return 0;
    }
    register int zero __asm__("r9") = 0;
    nvrm_cards[0].flags = 0x9797fade;
    nvrm_cards[0].a = 2;
    if (devctl(nvrm_ctl_fd, 0xc0380500, nvrm_cards, 56, (int *)zero) < 0) {
        if (nvrm_cards[0].flags != (int)0xbead2929)
            return 0;
        goto mismatch;
    }
    {
        nvrm_version v = { 0, 0, zero };
        if (devctl(nvrm_ctl_fd, 0xc0140503, &v, 20, 0) < 0) {
            fwrite(s_too_old, 1, 87, _Stderr);
            return 0;
        }
        if (((int *)&v.a)[1] == 2)
            return 1;
    }
mismatch:
    fwrite(s_api_mismatch, 1, 74, _Stderr);
    return 0;
}
