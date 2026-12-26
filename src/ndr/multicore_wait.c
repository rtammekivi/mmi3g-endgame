/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-rerun-cse-after-loop -fweb -fno-cse-follow-jumps */
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/select.h>
#include <sys/time.h>
#include <sys/slog.h>

extern int consoleFd __asm__("d_0809a918");
unsigned mcNow(void) __asm__("FUN_0806f120");
int waitInput(int *pfd, unsigned until) __asm__("FUN_08089c1c");

int waitInput(int *pfd, unsigned until)
{
    unsigned now = mcNow();
    unsigned ms = until - now;
    if (until <= now)
        ms = 1;
    int fd = -1;
    if (pfd != 0)
        fd = *pfd;
    int max = fd;
    if (fd < consoleFd)
        max = consoleFd;
    max++;
    fd_set rfds = { { 0 } };
    if (fd != -1)
        FD_SET(fd, &rfds);
    if (consoleFd != -1)
        FD_SET(consoleFd, &rfds);
    struct timeval tv;
    tv.tv_sec = ms / 1000;
    tv.tv_usec = ms % 1000 * 1000;
    int r = select(max, &rfds, 0, 0, &tv);
    if (r == -1) {
        unsigned d = ms;
        if (d > 100)
            d = 100;
        delay(d);
        return -2;
    }
    if (r == 0)
        return -2;
    if (consoleFd != -1 && FD_ISSET(consoleFd, &rfds))
        return consoleFd;
    if (fd != -1 && FD_ISSET(fd, &rfds))
        return fd;
    return -2;
}
