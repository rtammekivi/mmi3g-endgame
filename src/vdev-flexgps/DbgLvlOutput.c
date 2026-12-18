#include <errno.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <syslog.h>
#include <unistd.h>

extern int DbgLvl __asm__("d_08092c78");

void hb_error(const char *fmt, ...);

int DbgLvlOutput(int fd, int lvl, const char *fmt, va_list ap) __asm__("FUN_08040220");

int DbgLvlOutput(int fd, int lvl, const char *fmt, va_list ap)
{
    char buf[300];
    register int n __asm__("r9");

    if (fmt == NULL)
        return -1;
    n = 0;
    if ((DbgLvl > lvl) & (lvl != 3))
        ;
    else {
        if (lvl <= 10) {
            if (fd != 0) {
                n = vsnprintf(buf, sizeof(buf), fmt, ap);
                if (lvl == 3)
                    hb_error("%s", buf);
                if (write(fd, buf, n) != n)
                    return 1;
            } else {
                puts("$Err: DbgLvlOutput: OutputFd ung\xfcltig");
                n = vprintf(fmt, ap);
            }
        } else {
            vsyslog(LOG_ERR, fmt, ap);
            n = strlen(fmt);
        }
        if (n < 0) {
            int *e = &errno;

            if (printf("DbgLvlOut $Err: %d, errno = %d", n, *e) < 0)
                printf("Dideldumm %d\n", *e);
        }
    }
    return n;
}
