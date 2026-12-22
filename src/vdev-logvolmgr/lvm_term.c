#include <fcntl.h>
#include <pthread.h>
#include <stdlib.h>
#include <sys/select.h>
#include <termios.h>
#include <unistd.h>
#include "lvm.h"
#include "lvm_term.h"

#define LVM_TERM_DEVICE "/mnt/lvm/comif/console"
#define LVM_TERM_LFLAG (ISIG | ICANON | ECHO | ECHOE | ECHOK | ECHONL)

extern volatile int lvm_term_fd __asm__("d_08072dd8");

int lvm_term_set_tty(int fd)
{
    struct termios tio;

    if (tcgetattr(fd, &tio) != 0)
        return -1;
    tio.c_lflag |= LVM_TERM_LFLAG;
    tio.c_oflag |= OPOST;
    return tcsetattr(fd, TCSADRAIN, &tio);
}

int lvm_term_main(void)
{
    pthread_attr_t attr;

    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    lvm_term_fd = open(LVM_TERM_DEVICE, O_RDWR, 0);
    if (lvm_term_fd < 0) {
        printf("Could not connect to LVM\n");
        return -1;
    }
    lvm_term_set_tty(STDIN_FILENO);
    lvm_term_set_tty(STDOUT_FILENO);
    printf("LVM terminal, send BREAK to quit\n");
    if (pthread_create(NULL, &attr, lvm_term_recv_thread, NULL) != 0) {
        LVM_TRACE(LVM_LOG_ERROR, 79, "Could not create receiver thread\n");
        return -1;
    }
    if (pthread_create(NULL, &attr, lvm_term_send_thread, NULL) != 0) {
        LVM_TRACE(LVM_LOG_ERROR, 85, "Could not create senderr thread\n");
        return -1;
    }
    while (1)
        sleep(5);
}

void *lvm_term_recv_thread(void *arg)
{
    fd_set fds;
    char buf[0x100];
    struct timeval timeout;
    int ret;

    while (1) {
        FD_ZERO(&fds);
        FD_SET(lvm_term_fd, &fds);
        timeout.tv_sec = 4;
        timeout.tv_usec = 0;
        ret = select(lvm_term_fd + 1, &fds, NULL, NULL, &timeout);
        if (ret == -1)
            break;
        if (ret == 0)
            continue;
        if (ret > 0) {
            ret = read(lvm_term_fd, buf, sizeof(buf));
            if (ret > 0)
                write(STDOUT_FILENO, buf, ret);
        }
    }
    LVM_TRACE(LVM_LOG_ERROR, 123, "Error, Connection Lost\n");
    exit(0);
}

void *lvm_term_send_thread(void *arg)
{
    char buf[0x100];
    int size;

    while (1) {
        size = read(STDIN_FILENO, buf, sizeof(buf));
        if (size != -1)
            write(lvm_term_fd, buf, size);
    }
}

int lvm_term_run(void)
{
    return lvm_term_main();
}
