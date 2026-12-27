/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -funswitch-loops */
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>

void traceOut(int mod, int kind, const char *fmt, ...) __asm__("FUN_0806ee38");

struct CDrAdapterIO {
    virtual void Save(const char *p, int n) __asm__("FUN_08065b88");
    virtual void Load(char *p, int *n) __asm__("FUN_08065c2c");
};

#define DR_FILE "/HBpersistency/DeadReckoning_Calibration.bin"

void CDrAdapterIO::Save(const char *p, int n)
{
    int fd = open(DR_FILE, O_WRONLY | O_CREAT, 0600);
    if (fd < 0) {
        int err = errno;
        traceOut(50, 1, "Open %s for write failed, errno %d\n", DR_FILE, err);
        return;
    }
    do {
        int w = write(fd, p, n);
        n -= w;
        p += w;
    } while (n != 0);
    close(fd);
    traceOut(50, 2, "Write Dead Reckoning persistent data to %s finished\n", DR_FILE);
}

void CDrAdapterIO::Load(char *p, int *n)
{
    int fd = open(DR_FILE, O_RDONLY, 0);
    if (fd < 0) {
        int err = errno;
        traceOut(50, 1, "Open %s for read failed, errno %d\n", DR_FILE, err);
        return;
    }
    bool done = false;
    int left = *n;
    *n = 0;
    do {
        int r = read(fd, p, left);
        if (r == 0)
            done = true;
        p += r;
        *n += r;
        left -= r;
    } while (!done && left > 0);
    close(fd);
    traceOut(50, 2, "Load Dead Reckoning persistent data from %s finished\n", DR_FILE);
}
