#include <errno.h>
#include <string.h>
#include <unistd.h>
#include <sys/select.h>
#include "flexgps.h"

extern int (*FlexGPS_TimestampCb)(void) __asm__("d_08092a84");

int GpsDecAdapt_Decode(const unsigned char *buf, int len);

void doSelectRead(int fd)
{
    char buf[1024];
    fd_set rfds;
    struct timeval tv;
    int n;
    int nfds = fd + 1;

    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "doSelectRead \n");
    FD_ZERO(&rfds);
    FD_SET(fd, &rfds);
    tv.tv_sec = 15;
    tv.tv_usec = 0;
    for (;;) {
        n = select(nfds, &rfds, NULL, NULL, &tv);
        if (n == -1)
            break;
        if (n == 0) {
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, "select return with time out");
            continue;
        }
        if (FD_ISSET(fd, &rfds)) {
            n = read(fd, buf, sizeof(buf));
            if (n == -1) {
                DbgLvlOut(DbgFd, DbgLvlInfo + 3, "Error read - [%d] %s", errno, strerror(errno));
                DbgLvlOut(DbgFd, DbgLvlInfo + 3, "select - Error read - [%d] %s", errno, strerror(errno));
                continue;
            }
            DbgLvlOut(DbgFd, DbgLvlInfo, "GPSread ts=%d %db\n", FlexGPS_TimestampCb(), n);
            buf[n] = 0;
            if (n == 0)
                continue;
            DbgLvlOut(DbgFd, DbgLvlInfo, "\nGPS DATA: ts=%d %s\n\n", FlexGPS_TimestampCb(), buf);
            GpsDecAdapt_Decode((unsigned char *)buf, n);
        }
    }
    DbgLvlOut(DbgFd, DbgLvlInfo + 3, "select return -1");
}
