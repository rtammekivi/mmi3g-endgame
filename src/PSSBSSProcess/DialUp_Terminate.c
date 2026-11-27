/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DialUpPattern {
    const char *str;
    int result;
};

extern struct DialUpPattern dialUpTerminatePatterns[1] __asm__("d_08351e4f+49");

int kill(int pid, int sig) __asm__("FUN_08047938");
int close(int fd) __asm__("FUN_08049228");
int DialUp_Expect(int fd, int timeout, struct DialUpPattern *pat, unsigned int patSize, char **buf, unsigned int *len) __asm__("FUN_081618c4");
int DialUp_Terminate(int pid, int fdIn, int fdOut, int wait) __asm__("FUN_08161ad0");

int DialUp_Terminate(int pid, int fdIn, int fdOut, int wait)
{
    int ret = 0;

    if (kill(pid, 15) == 0) {
        if (wait == 1)
            ret = DialUp_Expect(fdIn, 30, dialUpTerminatePatterns, sizeof(dialUpTerminatePatterns), 0, 0);
    } else
        ret = 5;
    close(fdIn);
    close(fdOut);
    return ret;
}
