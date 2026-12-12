#include <errno.h>
#include <pthread.h>
#include <string.h>
#include "flexgps.h"

void *FlexGPS_ExtAntennaStateThread(void *arg) __asm__("FUN_08047480");

int FlexGPS_StartAntennaThread(void)
{
    pthread_attr_t attr;

    if (pthread_attr_init(&attr) != 0) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS $ERR on pthread_attr_init errno=- %d - %s\n", errno,
                  strerror(errno));
        return 1;
    }
    if (pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED) != 0) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS $ERR on pthread_attr_setdetachstate errno=- %d - %s\n", errno,
                  strerror(errno));
        return 1;
    }
    if (pthread_create(NULL, &attr, FlexGPS_ExtAntennaStateThread, NULL) != 0) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "vdev-flexpgs: $ERR on pthread_create - %d - %s\n", errno, strerror(errno));
        return 1;
    }
    return 0;
}
