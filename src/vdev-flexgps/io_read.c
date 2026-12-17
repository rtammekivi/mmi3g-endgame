#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "flexgps.h"
#include "flexgps_resmgr.h"

int FlexGPS_TelegQueue_Aeltestes_read(void *buf, int max) __asm__("FUN_08049e00");
int FlexGPS_Timestamp(void) __asm__("FUN_08041ea0");
int FlexGPS_Telegramm_Show(void *t, int fd) __asm__("FUN_0804a020");

int io_read(resmgr_context_t *ctp, io_read_t *msg, iofunc_ocb_t *ocb)
{
    int nonblock;
    int status;
    int nbytes;
    int total;
    int n;
    char *buf;
    struct timespec ts;

    DbgLvlOut(DbgFd, DbgLvlInfo, "vdev-flexpgs: attempt to read GPS driver\n");
    if ((status = iofunc_read_verify(ctp, msg, ocb, &nonblock)) != EOK)
        return status;
    if ((msg->i.xtype & _IO_XTYPE_MASK) != _IO_XTYPE_NONE)
        return ENOSYS;
    nbytes = msg->i.nbytes;
    if (nbytes > 0) {
        if (nbytes > 0x1000)
            nbytes = 0x1000;
        buf = malloc(nbytes);
        if (buf == NULL)
            return ENOMEM;
        total = 0;
        DbgLvlOut(DbgFd, DbgLvlInfo, "vdev-flexpgs: Enter flexgps_read blocking\n");
        if (ocb->attr != NULL && iofunc_attr_unlock(ocb->attr) != 0)
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, "%s: Unlock of attribute structure failed", __func__);
        do {
            n = FlexGPS_TelegQueue_Aeltestes_read(buf, nbytes);
            if (n == -1) {
                DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                          "vdev-flexpgs: Read blocking: $ERR in FlexGPS_TelegQueue_Aeltestes_read()\n");
            } else if (n != 0) {
                if (DbgLvlOut(DbgFd, DbgLvlInfo, "vdev-flexpgs: Read blocking: ts=%d \n", FlexGPS_Timestamp()) != 0)
                    FlexGPS_Telegramm_Show(buf, DbgFd);
                total += n;
            } else if (total == 0) {
                ts.tv_sec = 0;
                ts.tv_nsec = 50000000;
                nanosleep(&ts, NULL);
            }
        } while (total == 0);
        if (ocb->attr != NULL && iofunc_attr_lock(ocb->attr) != 0)
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, "%s: Lock of attribute structure failed", __func__);
        if (resmgr_msgwrite(ctp, buf, total, 0) == -1)
            DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                      "vdev-flexpgs: Read bl: $ERR in resmgr_msgwrite() retCnt = %d errno = %d -> '%s'\n", total,
                      errno, strerror(errno));
        _IO_SET_READ_NBYTES(ctp, total);
        free(buf);
    } else {
        _IO_SET_READ_NBYTES(ctp, 0);
    }
    return EOK;
}
