#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <unistd.h>
#include "mc_log.h"

extern struct termios tty_termios __asm__("d_08060370");
extern struct winsize tty_winsize __asm__("d_080603d4");

void tty_print_termios(struct termios *t) __asm__("FUN_080589a0");
int tty_set_termios(struct termios *t) __asm__("FUN_08058b00");
int tty_set_winsize(struct winsize *ws) __asm__("FUN_08058b60");
void console_tty_init(void) __asm__("FUN_0804b6e0");

void console_tty_init(void)
{
    int fd = 1;

    if (tcgetattr(fd, &tty_termios)) {
        perror("tcgetattr stdout");
        fd = open("/dev/ser1", O_RDWR);
        if (fd < 0)
            perror("opening ser1");
        else if (tcgetattr(fd, &tty_termios))
            perror("tcgetattr ser1");
    }
    if (fd > 1)
        close(fd);
    tty_winsize.ws_row = 24;
    tty_winsize.ws_col = 80;
    tty_winsize.ws_xpixel = 0;
    tty_winsize.ws_ypixel = 0;
    tty_print_termios(&tty_termios);
    tty_set_termios(&tty_termios);
}

void tty_print_termios(struct termios *t)
{
    char buf[0x400];
    int n;
    int i;

    if (t == NULL)
        return;
    n = snprintf(buf, sizeof(buf), "\tiflag  = %04lX, oflag = %04lX\n", t->c_iflag, t->c_oflag);
    n += snprintf(buf + n, sizeof(buf) - n, "\tcflag  = %04lX, lflag = %04lX\n", t->c_cflag, t->c_lflag);
    n += snprintf(buf + n, sizeof(buf) - n, "\tispeed = %04lX => %d\n", t->c_ispeed, cfgetispeed(t));
    n += snprintf(buf + n, sizeof(buf) - n, "\tospeed = %04lX => %d\n", t->c_ospeed, cfgetospeed(t));
    n += snprintf(buf + n, sizeof(buf) - n, "\tcchars = ");
    for (i = 0; i < 40; i++)
        n += snprintf(buf + n, sizeof(buf) - n, "%02x,", t->c_cc[i]);
    MC_DEBUG(3, 0x800, "%s\n", buf);
}

int tty_set_termios(struct termios *t)
{
    if (t == NULL)
        return -1;
    t->c_iflag = 0x2d02;
    t->c_oflag = 1;
    t->c_cflag = 0x4b0;
    t->c_lflag = 0x8a01;
    cfsetispeed(t, 57600);
    cfsetospeed(t, 57600);
    return 0;
}

int tty_set_winsize(struct winsize *ws)
{
    if (ws == NULL)
        return EINVAL;
    ws->ws_row = 24;
    ws->ws_col = 80;
    ws->ws_xpixel = 0;
    ws->ws_ypixel = 0;
    return 0;
}
