#include <fcntl.h>
#include <stdio.h>
#include <time.h>
#include <unistd.h>

void bt_speed_dbg(int speed, int def, int state)
{
    char line[96];
    struct timespec ts;
    int fd;

    fd = open("/fs/tmpfs/iom_dbg.txt", O_WRONLY | O_CREAT | O_APPEND, 0666);
    if (fd < 0)
        return;
    clock_gettime(CLOCK_REALTIME, &ts);
    write(fd, line, sprintf(line, "%ld.%03ld mme speed req=%d def=%d state=%d\n", ts.tv_sec, ts.tv_nsec / 1000000,
                            speed, def, state));
    close(fd);
}
