#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "flexgps.h"

extern void *FlexGPS_FwBuf __asm__("d_08092c74");

int FlexGPS_CheckOpenFile(const char *name, const char *desc, off_t *pSize);
int FlexGPS_ParseFwHeader(const void *hdr, struct FlexGPS_UpdateInfo *u);
void FlexGPS_startUpdate(const struct FlexGPS_UpdateInfo *u);

int FlexGPS_initiate_GPS_Fw_Update(const char *name)
{
    struct FlexGPS_UpdateInfo info;
    off_t size;
    int fd, n, ret;

    if (name == NULL) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS_initiate_GPS_Fw_Update() $ERR kein Fw-Filename in = %s\n", name);
        return -1;
    }
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "FLEXGPS_DRV_IOCTL_FIRMWARE_UPDATE_FILE mit Upd-DB-Filename   = %s\n", name);
    fd = FlexGPS_CheckOpenFile(name, "Fw-DB-Filename", &size);
    if (fd == -1) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS Update $ERR (0x%X) open mit Fw-db-Filename = %s\n", errno, name);
        return -1;
    }
    if (size > 1000000) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS Update $ERR File zu gro\xdf  Fw-db-Filename = %s -> (%d Bytes) = %s\n",
                  name, size);
        return -3;
    }
    FlexGPS_FwBuf = malloc(size);
    if (FlexGPS_FwBuf == NULL) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS Update $ERR (0x%X -> %s) malloc mit size %d\n", errno, strerror(errno),
                  size);
        return -4;
    }
    DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS Update malloc GPS_Fw_db_Datei_Puffer (0x%X , %dbytes )\n", FlexGPS_FwBuf,
              size);
    n = read(fd, FlexGPS_FwBuf, size);
    if (n == -1) {
        free(FlexGPS_FwBuf);
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS Update $ERR (0x%X -> %s) read mit Filename(fd = %d) = %s; size %d\n",
                  errno, strerror(errno), fd, name, size);
        return -5;
    }
    close(fd);
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "FlexGPS Update nach read mit Filename = %s -> %d von %d Bytes gelesen.\n", name,
              n, size);
    ret = FlexGPS_ParseFwHeader(FlexGPS_FwBuf, &info);
    if (ret != 0) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS Update $ERR prepare_pointer (ret = %d) mit Filename '%s'; size %d\n",
                  ret, name, size);
    } else
        FlexGPS_startUpdate(&info);
    return 0;
}
