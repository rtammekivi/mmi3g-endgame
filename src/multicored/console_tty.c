#include <fcntl.h>
#include <stdio.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <unistd.h>

extern struct termios tty_termios __asm__("d_08060370");
extern struct winsize tty_winsize __asm__("d_080603d4");

void tty_print_termios(struct termios *t) __asm__("FUN_080589a0");
void tty_set_termios(struct termios *t) __asm__("FUN_08058b00");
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
