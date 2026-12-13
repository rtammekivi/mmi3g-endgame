#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <time.h>
#include "flexgps.h"

extern int DbgLvl __asm__("d_08092c78");
extern char *DbgDevName __asm__("d_08092c84");

void reopenDebugDevice(int *origLvl)
{
    int retry = 0;
    struct timespec ts;

    do {
        DbgFd = open(DbgDevName, O_RDWR, 0);
        if (DbgFd == -1) {
            if (retry == 10) {
                retry = 0;
                DbgLvlOut(stdout->_Handle, DbgLvlInfo + 3,
                          "$ERR still can not open debug device %s errno (%d)",
                          DbgDevName, errno);
            }
            retry++;
            DbgLvl = DbgLvlInfo + 99;
        } else {
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, "...OK, at last the debug device could be opened");
            DbgLvl = *origLvl;
        }
        ts.tv_sec = 1;
        ts.tv_nsec = 0;
        nanosleep(&ts, 0);
    } while (DbgFd == -1);
}
