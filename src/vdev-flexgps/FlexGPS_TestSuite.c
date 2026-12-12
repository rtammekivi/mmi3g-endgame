#include <errno.h>
#include <fcntl.h>
#include <ioctl.h>
#include "flexgps.h"

int FlexGPS_TestSuite(void)
{
    struct FlexGPS_StoerGen cmd;
    int fd;
    int ret;

    fd = open("/FlexGPS/Data", O_WRONLY, 0);
    if (fd == -1)
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS_TestSuite(): $ERR: GPS-Treiber %s kann nicht ge\366ffnet werden.errno = %d\n",
                  "/FlexGPS/Data", errno);
    cmd.cmd = 1;
    cmd.cnt = 2;
    cmd.val = 120;
    ret = ioctl(fd, 0xc0040514, &cmd);
    DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS_Drv FLEXGPS_IOCTL_STOERGENERATOR = %u", ret);
    return 0;
}
