/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DialUpPattern {
    const char *str;
    int result;
};

struct DialUpProcList;

extern const char s_logfd[] __asm__("s_08351c84");
extern const char s_pctd[] __asm__("d_08351c90");
extern const char s_pppd[] __asm__("s_08351c94");
extern struct DialUpPattern dialUpSpawnPatterns[6] __asm__("d_08351e4f+1");

int DialUp_SplitArgs(char ***argv, const char *cmd) __asm__("FUN_081616e8");
int pipe(int *fds) __asm__("FUN_08047698");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int strcmp(const char *a, const char *b) __asm__("FUN_08048508");
int snprintf(char *buf, unsigned int n, const char *fmt, ...) __asm__("FUN_08046c18");
int spawnvp(int mode, const char *path, char **argv) __asm__("FUN_08047bf4");
int close(int fd) __asm__("FUN_08049228");
int DialUp_Expect(int fd, int timeout, struct DialUpPattern *pat, unsigned int patSize, char **buf, unsigned int *len) __asm__("FUN_081618c4");
int DialUp_ProcListAdd(struct DialUpProcList *l, const char *name, int pid, int fdIn, int fdOut) __asm__("FUN_08161580");
int DialUp_Terminate(int pid, int fdIn, int fdOut, int wait) __asm__("FUN_08161ad0");
int DialUp_Spawn(const char *cmd, struct DialUpProcList *l, const char *name) __asm__("FUN_08161b3c");

int DialUp_Spawn(const char *cmd, struct DialUpProcList *l, const char *name)
{
    char **argv;
    int fds[2];
    unsigned int i = 0;
    int found = 0;
    int pid;
    int ret;

    if (DialUp_SplitArgs(&argv, cmd) == 0)
        return 5;
    if (pipe(fds) == -1) {
        internStarRec_PAL_free(argv);
        return 5;
    }
    for (; argv[i] != 0; i++) {
        if (strcmp(argv[i], s_logfd) == 0) {
            if (snprintf(argv[i], 13, s_pctd, fds[1]) > 0)
                found = 1;
            break;
        }
    }
    if (found == 0 || (pid = spawnvp(1, s_pppd, argv), internStarRec_PAL_free(argv), pid == -1)) {
        close(fds[0]);
        close(fds[1]);
        return 5;
    }
    ret = DialUp_Expect(fds[0], 30, dialUpSpawnPatterns, sizeof(dialUpSpawnPatterns), 0, 0);
    if (ret == 0) {
        if (DialUp_ProcListAdd(l, name, pid, fds[0], fds[1]) == 0)
            ret = 5;
    }
    if (ret != 0)
        DialUp_Terminate(pid, fds[0], fds[1], 0);
    return ret;
}
