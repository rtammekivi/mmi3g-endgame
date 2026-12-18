#include <devctl.h>
#include <errno.h>
#include <string.h>
#include <sys/ioctl.h>
#include "flexgps.h"
#include "flexgps_resmgr.h"

extern int FlexGPS_MgrState __asm__("d_0808e4a4");

int FlexGPS_TelegLen_Aeltestes_get(void) __asm__("FUN_08049f60");
int SetFlexGPS_Managerstate_from_driver(int a, int b) __asm__("FUN_080471c0");
int FlexGPS_GPS_VersionenAbfragen(void *out) __asm__("FUN_08042940");
int FlexGPS_GPS_AntennenStatusAbfragen(void) __asm__("FUN_08042de0");
int FlexGPS_GPS_HWStatusAbfragen(void *out) __asm__("FUN_08042cc0");
const char *FlexGPS_getLabel(void) __asm__("FUN_0804a1a0");
int FlexGPS_initiate_GPS_Fw_Update(const char *name) __asm__("FUN_0804a680");
int FlexGPS_getUpdateStatus(void *st) __asm__("FUN_08044680");
const char *hb_version(void) __asm__("FUN_0804d0a0");
int FlexGPS_getPublicDrvState(void) __asm__("FUN_08046720");
int FlexGPS_setUpdateBaudrate(int baud) __asm__("FUN_080473c0");
int FlexGPS_getGPSFlashStatus(void) __asm__("FUN_08042f80");

int flexgps_io_devctl(resmgr_context_t *ctp, io_devctl_t *msg, iofunc_ocb_t *ocb)
{
    void *data;
    int status;
    int ret;
    int nbytes;
    int st;

    if (msg == NULL)
        return ENOTTY;
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "vdev-flexpgs: (%s) flexgps_devctl received dcmd=0x%x \n", __progname,
              msg->i.dcmd);
    if ((st = iofunc_devctl_default(ctp, msg, ocb)) != _RESMGR_DEFAULT)
        return st;
    status = nbytes = ret = 0;
    data = _DEVCTL_DATA(msg->i);
    switch ((unsigned int)msg->i.dcmd) {
    case 0xc0040501:
    case 0xc0040506:
    case 0xc0040507:
    case 0xc0040508:
    case 0xc0040509:
    case 0xc004050f:
    case 0xc0040510:
    case 0xc0040511:
    case 0xc0040514:
        break;
    case 0xc0040503:
        ret = FlexGPS_GPS_VersionenAbfragen(data);
        nbytes = 148;
        if (ret != 0)
            return EIO;
        break;
    case 0xc0040505:
        ret = FlexGPS_GPS_HWStatusAbfragen(data);
        nbytes = 72;
        if (ret != 0)
            return EIO;
        break;
    case 0xc0040502:
        DbgLvlOut(DbgFd, DbgLvlInfo + 1,
                  " %s FLEXGPS_DRV_IOCTL_RESET_GPS_HW try to reset GPS receiver, ResetType %d (0=HW,1=SW,2=Factory)\n",
                  __progname, *(int *)data);
        status = SetFlexGPS_Managerstate_from_driver(0, *(int *)data);
        if (status == 0)
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, " %s FLEXGPS_DRV_IOCTL_RESET_GPS_HW OK - GPS will be reset, type %d\n",
                      __progname, *(int *)data);
        else
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, " %s FLEXGPS_DRV_IOCTL_RESET_GPS_HW ERROR - error %d \n", __progname,
                      status);
        break;
    case 0xc0040504:
        ret = FlexGPS_GPS_AntennenStatusAbfragen();
        break;
    case 0xc004051d:
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, " %s called FLEXGPS_DRV_IOCTL_GET_GPS_FLASH_AVAILABILITY\n", __progname);
        ret = FlexGPS_getGPSFlashStatus();
        DbgLvlOut(DbgFd, DbgLvlInfo + 1, " %s FLEXGPS_DRV_IOCTL_GET_GPS_FLASH_AVAILABILITY return %d\n", __progname,
                  ret);
        break;
    case 0xc0040512:
        nbytes = strlen(FlexGPS_getLabel()) + 1;
        if (msg->i.nbytes <= nbytes)
            nbytes = msg->i.nbytes;
        strncpy(data, FlexGPS_getLabel(), nbytes);
        break;
    case 0xc0040519:
        nbytes = strlen(hb_version()) + 1;
        if (msg->i.nbytes <= nbytes)
            nbytes = msg->i.nbytes;
        strncpy(data, hb_version(), nbytes);
        break;
    case FIONREAD:
    case 0xc0040516:
        ret = FlexGPS_TelegLen_Aeltestes_get();
        ocb->attr->nbytes += 222;
        break;
    case 0xc004051c: {
        int baud;
        DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                  "%s: devctl FLEXGPS_DRV_IOCTL_SET_FIRMWARE_UPDATE_DOWNLOAD_BAUDRATE entered", __progname);
        baud = *(int *)data;
        ret = FlexGPS_setUpdateBaudrate(baud);
        DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                  "%s: devctl FLEXGPS_DRV_IOCTL_SET_FIRMWARE_UPDATE_DOWNLOAD_BAUDRATE baud=%d, return %d ", __progname,
                  baud, ret);
        nbytes = 4;
        break;
    }
    case 0xc0040517:
        status = FlexGPS_initiate_GPS_Fw_Update(data);
        if (status != 0)
            DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                      "%s: devctl FLEXGPS_DRV_IOCTL_FIRMWARE_UPDATE_FILE error on open filename(%d) = %s -> %d\n",
                      __progname, msg->i.nbytes, data, status);
        nbytes = 4;
        ret = status;
        break;
    case 0xc0040518:
        DbgLvlOut(DbgFd, DbgLvlInfo + 1,
                  "%s: devctl FLEXGPS_DRV_IOCTL_FIRMWARE_UPDATE_STATUS command(%d) =  %d\n", __progname,
                  msg->i.nbytes, *(int *)data);
        if (FlexGPS_getUpdateStatus(data) != 0)
            DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                      "%s: ERROR devctl FLEXGPS_DRV_IOCTL_FIRMWARE_UPDATE_STATUS command(%d) -> %d ?= %d unknown\n",
                      __progname, nbytes, ret, ((int *)data)[2]);
        nbytes = 12;
        ret = ((int *)data)[2];
        DbgLvlOut(DbgFd, DbgLvlInfo + 1,
                  "%s: devctl FLEXGPS_DRV_IOCTL_FIRMWARE_UPDATE_STATUS command(%d) -> %d ?= %d\n", __progname, nbytes,
                  ret, ((int *)data)[2]);
        break;
    case 0xc004051b:
        DbgLvlOut(DbgFd, DbgLvlInfo + 1, "%s: devctl FLEXGPS_DRV_IOCTL_GET_DRV_STATE command(%d) =  %d\n", __progname,
                  msg->i.nbytes, *(int *)data);
        nbytes = 4;
        ret = FlexGPS_getPublicDrvState();
        DbgLvlOut(DbgFd, DbgLvlInfo + 1, "%s: devctl FLEXGPS_DRV_IOCTL_GET_DRV_STATE command(%d) -> %d ?= %d\n",
                  __progname, nbytes, ret, ((int *)data)[2]);
        break;
    case 0xc004051a:
        DbgLvlOut(DbgFd, DbgLvlInfo + 1,
                  "%s: devctl FLEXGPS_DRV_IOCTL_GET_INT_DRV_STATE command(%d) =  %d\n", __progname, msg->i.nbytes,
                  *(int *)data);
        nbytes = 4;
        ret = FlexGPS_MgrState;
        DbgLvlOut(DbgFd, DbgLvlInfo + 1,
                  "%s: devctl FLEXGPS_DRV_IOCTL_GET_INT_DRV_STATE command(%d) -> %d ?= %d\n", __progname, nbytes, ret,
                  ((int *)data)[2]);
        break;
    default:
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS_Drv/FlexGPS_Ioctl $Error! Unsupp Cmd %d\n", msg->i.dcmd);
        errno = ENXIO;
        return ENOSYS;
    }
    memset(&msg->o, 0, sizeof(msg->o));
    msg->o.ret_val = ret;
    msg->o.nbytes = nbytes;
    if (status == 0)
        return _RESMGR_PTR(ctp, &msg->o, sizeof(msg->o) + nbytes);
    return status;
}
