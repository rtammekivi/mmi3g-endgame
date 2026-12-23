#include <devctl.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "lvm.h"
#include "tool.h"
#include "tool_auth.h"

#define DCMD_CAM_PASS_THRU 0xc0340c07
#define CAM_DIR_IN 0x40
#define CAM_SEGMENT_SIZE 0x800

typedef struct cam_pass_thru {
    unsigned int flags;
    unsigned int f04;
    unsigned char status;
    unsigned int f0c;
    unsigned int timeout;
    unsigned char sense_len;
    unsigned char cdb_len;
    unsigned int sense_ptr;
    unsigned int data_ptr;
    unsigned int data_len;
    unsigned char cdb[16];
} cam_pass_thru_t;

int tool_cam_scsi_command(int fd, const void *cdb, int cdb_len, int in, void *data, unsigned int size, void *sense,
                          int sense_len)
{
    int n = 0;
    unsigned int left = size;
    cam_pass_thru_t cmd = { 0 };
    iov_t iov[132];
    iov_t segs[100];
    int parts;
    int ret;
    int i;

    cmd.flags |= in ? CAM_DIR_IN : 0;
    cmd.cdb_len = cdb_len;
    memcpy(cmd.cdb, cdb, cdb_len);
    cmd.data_len = size;
    cmd.timeout = 0;
    cmd.sense_len = sense_len;
    cmd.sense_ptr = sizeof(cmd);
    if (size != 0)
        cmd.data_ptr = sizeof(cmd) + cmd.sense_len;
    LVM_TRACE(LVM_LOG_TRACE, 36, "CAM sense len: %d\n", cmd.sense_len);
    LVM_TRACE(LVM_LOG_TRACE, 37, "CAM sense ptr: %lx\n", cmd.sense_ptr);
    LVM_TRACE(LVM_LOG_TRACE, 38, "CAM xfer len:  %ld\n", cmd.data_len);
    LVM_TRACE(LVM_LOG_TRACE, 39, "CAM xfer ptr:  %lx\n", cmd.data_ptr);
    LVM_TRACE(LVM_LOG_TRACE, 40, "CAM timeout:   %ld\n", cmd.timeout);
    LVM_TRACE(LVM_LOG_TRACE, 41, "CAM CDB len:   %d\n", cmd.cdb_len);
    LVM_TRACE(LVM_LOG_TRACE, 42, "CAM flags:     %ld\n", cmd.flags);
    SETIOV(&iov[0], &cmd, sizeof(cmd));
    SETIOV(&iov[1], sense, sense_len);
    parts = 2;
    while (left != 0) {
        if (left > CAM_SEGMENT_SIZE)
            segs[n].iov_len = CAM_SEGMENT_SIZE;
        else
            segs[n].iov_len = left;
        segs[n].iov_base = data;
        data = (char *)data + segs[n].iov_len;
        left -= segs[n].iov_len;
        n++;
    }
    for (i = 0; i < n; i++) {
        SETIOV(&iov[parts], segs[i].iov_base, segs[i].iov_len);
        parts++;
    }
    ret = devctlv(fd, DCMD_CAM_PASS_THRU, parts, parts, iov, iov, NULL);
    if (ret == 0)
        return cmd.status;
    LVM_TRACE(LVM_LOG_ERROR, 76, "devctlv failed, errno = %d, status %d\n", errno, cmd.status);
    return ~errno;
}
