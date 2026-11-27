#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <devctl.h>
#include <sys/mman.h>
#include <sys/dcmd_cam.h>
#include "mldr.h"

static const char name_Devctl[16];
static const char name_Cmd[13];
static const char name_OpInquiry[19];
static const char name_OpMediaStatus[23];
static const char name_OpReadDvdStructPhysicalInfo[37];
static const char name_OpReadDvdStructBCA[28];
static const char name_OpMechStatus[22];
static const char name_OpReadCapacity[24];
static const char name_OpSetCdSpeed[22];

int AtapiCtrlDeviceOpen(struct atapi_device *dev, int *fd)
{
    int ret = 0;
    int n;

    if (dev != NULL && fd != NULL) {
        n = snprintf(dev->path, sizeof dev->path, "/dev/cam0/00%d", dev->unit);
        if (n < 0)
            ret = n;
        if (ret == 0) {
            *fd = open(dev->path, O_RDONLY);
            if (*fd < 0) {
                ret = *fd;
                *fd = 0;
                slogf(MLDR_SLOGC, 6, "libmldr:%s:: could not open device (%s)", __FUNCTION__, dev->path);
            }
        }
    } else {
        ret = MLDR_EINVAL;
    }
    return ret;
}

int AtapiCtrlDeviceClose(struct atapi_device *dev, int *fd)
{
    int ret = 0;

    if (dev != NULL && fd != NULL) {
        if (*fd > 0) {
            ret = close(*fd);
            *fd = 0;
        }
    } else {
        ret = MLDR_EINVAL;
    }
    return ret;
}

int AtapiCtrlDevctl(struct atapi_device *dev, int *fd, int cmd, void *data, int size)
{
    int ret = 0;

    if (dev != NULL && fd != NULL && cmd != 0) {
        ret = devctl(*fd, cmd, data, size, NULL);
        if (ret == EIO || ret == EBADF) {
            ret = AtapiCtrlDeviceClose(dev, fd);
            if (ret == 0) {
                ret = AtapiCtrlDeviceOpen(dev, fd);
                if (ret == 0)
                    ret = devctl(*fd, cmd, data, size, NULL);
            }
        }
        if (dev->gen.debug)
            slogf(MLDR_SLOGC, 6, "libmldr:%s:: issued devctl(0x%08x), res(%d)", name_Devctl, cmd, ret);
    } else {
        ret = MLDR_EINVAL;
    }
    return ret;
}

int AtapiCtrlCmd(struct atapi_device *dev, int *fd, unsigned flags, const void *cdb, unsigned cdblen,
                 void *data, unsigned datalen, unsigned *resid, unsigned char *sense)
{
    iov_t iov[3];
    CAM_PASS_THRU cpt;
    int ret = 0;
    int n;
    int status;

    if (dev != NULL && fd != NULL && cdb != NULL) {
        memset(&cpt, 0, sizeof cpt);
        if (flags & 4)
            cpt.cam_flags |= CAM_DIR_OUT;
        if (flags & 1)
            cpt.cam_flags |= CAM_DIR_IN;
        if (cpt.cam_flags == 0)
            cpt.cam_flags = CAM_DIR_NONE;
        if (flags & 8)
            cpt.cam_flags |= 0x10000;
        if (flags & 16)
            cpt.cam_flags |= CAM_DATA_PHYS;
        cpt.cam_cdb_len = 12;
        cpt.cam_timeout = 0;
        if (cdblen <= 12)
            memcpy(cpt.cam_cdb, cdb, cdblen);
        else
            memcpy(cpt.cam_cdb, cdb, 12);
        SETIOV(&iov[0], &cpt, sizeof cpt);
        n = 1;
        if (sense != NULL) {
            cpt.cam_sense_len = 32;
            cpt.cam_sense_ptr = sizeof cpt;
            SETIOV(&iov[1], sense, 32);
            n = 2;
        }
        if (datalen != 0) {
            if (flags & 16) {
                off_t paddr = 0;

                if (mem_offset(data, NOFD, 1, &paddr, 0) == -1)
                    return MLDR_EINVAL;
                cpt.cam_data_ptr = paddr;
            } else {
                cpt.cam_data_ptr = cpt.cam_sense_len + sizeof cpt;
                cpt.cam_dxfer_len = datalen;
                SETIOV(&iov[n], data, datalen);
                n++;
            }
        }
        ret = devctlv(*fd, DCMD_CAM_PASS_THRU, n, n, iov, iov, NULL);
        if (ret == EIO || ret == EBADF) {
            ret = AtapiCtrlDeviceClose(dev, fd);
            if (ret == 0) {
                ret = AtapiCtrlDeviceOpen(dev, fd);
                if (ret == 0)
                    ret = devctlv(*fd, DCMD_CAM_PASS_THRU, n, n, iov, iov, NULL);
            }
        } else if (ret == EAGAIN) {
            ret = devctlv(*fd, DCMD_CAM_PASS_THRU, n, n, iov, iov, NULL);
        }
        if (ret == 0) {
            status = cpt.cam_status & CAM_STATUS_MASK;
            if (status == CAM_REQ_ABORTED) {
                slogf(MLDR_SLOGC, 6, "libmldr:%s:: aborted, issue retry", name_Cmd);
                ret = devctlv(*fd, DCMD_CAM_PASS_THRU, n, n, iov, iov, NULL);
                status = cpt.cam_status & CAM_STATUS_MASK;
            }
            if (status == CAM_SEL_TIMEOUT || status == CAM_CMD_TIMEOUT || status == CAM_REQ_ABORTED) {
                ret = 260;
                if (dev->gen.debug)
                    slogf(MLDR_SLOGC, 6, "libmldr:%s:: generate timeout, cam_status(0x%02x)", name_Cmd, status);
            } else if (sense != NULL && status == CAM_SCSI_BUS_RESET) {
                sense[2] = 6;
                sense[12] = 0x29;
                sense[13] = 0;
                if (dev->gen.debug)
                    slogf(MLDR_SLOGC, 6, "libmldr:%s:: generate sw_reset", name_Cmd);
            }
            if (resid != NULL)
                *resid = cpt.cam_dxfer_len;
        }
    } else {
        ret = MLDR_EINVAL;
    }
    return ret;
}

int AtapiCtrlOpEject(struct atapi_device *dev, int *fd)
{
    struct atapi_sense sense;
    unsigned char cdb[6];
    int ret = 0;

    if (dev != NULL && fd != NULL) {
        memset(&sense, 0, sizeof sense);
        memset(cdb, 0, sizeof cdb);
        cdb[0] = 0x1b;
        cdb[1] = 1;
        cdb[4] = 2;
        ret = AtapiCtrlCmd(dev, fd, 8, cdb, sizeof cdb, NULL, 0, NULL, sense.b);
    } else {
        ret = MLDR_EINVAL;
    }
    return ret;
}

int AtapiCtrlOpRetract(struct atapi_device *dev, int *fd)
{
    struct atapi_sense sense;
    unsigned char cdb[6];
    int ret = 0;

    if (dev != NULL && fd != NULL) {
        memset(&sense, 0, sizeof sense);
        memset(cdb, 0, sizeof cdb);
        cdb[0] = 0x1b;
        cdb[1] = 1;
        cdb[4] = 3;
        ret = AtapiCtrlCmd(dev, fd, 0, cdb, sizeof cdb, NULL, 0, NULL, sense.b);
    } else {
        ret = MLDR_EINVAL;
    }
    return ret;
}

unsigned AtapiCtrlGetSenseErrorCode(struct atapi_sense sense)
{
    unsigned code;

    {
        unsigned short lo = sense.b[13] | sense.b[12] << 8;
        unsigned short hi = sense.b[2] | sense.b[0] << 8;

        code = (lo | hi << 16) & 0xffffff;
    }
    switch (code) {
    case 0x30200:
    case 0x31000:
    case 0x31100:
    case 0x31101:
    case 0x31102:
    case 0x31103:
    case 0x31104:
    case 0x31105:
    case 0x31106:
        code = 0x30200;
        break;
    case 0x62900:
    case 0x62901:
    case 0x62902:
    case 0x62903:
    case 0x62904:
        code = 0x62900;
        break;
    }
    return code;
}

int AtapiCtrlOpInquiry(struct atapi_device *dev, int *fd, struct mldr_driveinfo *info, unsigned *err)
{
    unsigned char cdb[6];
    unsigned char data[96];
    struct atapi_sense sense;
    unsigned code = 0;
    int ret = MLDR_EINVAL;

    if (dev != NULL && fd != NULL && info != NULL) {
        memset(&sense, 0, sizeof sense);
        memset(cdb, 0, sizeof cdb);
        memset(data, 0, sizeof data);
        cdb[0] = 0x12;
        cdb[4] = sizeof data;
        ret = AtapiCtrlCmd(dev, fd, 1, cdb, sizeof cdb, data, sizeof data, NULL, sense.b);
        if (ret == 0) {
            if (sense.b[13] != 0 || sense.b[12] != 0 || sense.b[2] != 0 || sense.b[0] != 0) {
                code = AtapiCtrlGetSenseErrorCode(sense);
                if (code != 0 && dev->gen.debug)
                    slogf(MLDR_SLOGC, 6, "libmldr:%s:: sense error(0x%08X)", name_OpInquiry, code);
            }
            memset(info, 0, sizeof *info);
            memcpy(info->product, &data[16], 16);
            memcpy(info->revision, &data[32], 4);
            memcpy(info->vendor, &data[8], 8);
            if (data[4] > 36)
                memcpy(info->vspecific, &data[36], 20);
        }
        if (err != NULL)
            *err = code;
    }
    return ret;
}

int AtapiCtrlOpMediaStatus(struct atapi_device *dev, int *fd, unsigned char *present, unsigned char *open,
                           unsigned *err)
{
    struct __attribute__((packed)) {
        unsigned char op;
        unsigned char immed;
        unsigned char r2[2];
        unsigned char cls;
        unsigned char r5[2];
        unsigned short alloc;
        unsigned char control;
    } cdb;
    unsigned char data[8];
    struct atapi_sense sense;
    int ret = MLDR_EINVAL;
    unsigned code = 0;
    int is_present = 0;
    int is_open = 0;

    if (dev != NULL && fd != NULL) {
        memset(&cdb, 0, sizeof cdb);
        memset(data, 0, sizeof data);
        memset(&sense, 0, sizeof sense);
        cdb.op = 0x4a;
        cdb.immed = 1;
        cdb.cls = 0x10;
        cdb.alloc = sizeof data;
        ret = AtapiCtrlCmd(dev, fd, 1, &cdb, sizeof cdb, data, sizeof data, NULL, sense.b);
        if (ret == 0) {
            if (sense.b[13] != 0 || sense.b[12] != 0 || sense.b[2] != 0 || sense.b[0] != 0) {
                code = AtapiCtrlGetSenseErrorCode(sense);
                if (code != 0 && dev->gen.debug)
                    slogf(MLDR_SLOGC, 6, "libmldr:%s:: sense error(0x%08X)", name_OpMediaStatus, code);
            } else {
                if (data[5] & 2)
                    is_present = 1;
                if (data[5] & 1)
                    is_open = 1;
            }
            if (open != NULL)
                *open = is_open;
            if (present != NULL)
                *present = is_present;
            if (err != NULL)
                *err = code;
        }
    }
    return ret;
}

int AtapiCtrlOpReadDvdStructPhysicalInfo(struct atapi_device *dev, int *fd, unsigned char layer,
                                         struct dvd_physinfo *info, unsigned *err)
{
    unsigned char cdb[12];
    unsigned char data[0x804];
    struct atapi_sense sense;
    unsigned code = 0;
    int ret = MLDR_EINVAL;

    if (dev != NULL && fd != NULL) {
        memset(cdb, 0, sizeof cdb);
        memset(data, 0, sizeof data);
        memset(&sense, 0, sizeof sense);
        cdb[0] = 0xad;
        cdb[7] = 0;
        cdb[10] = 0;
        cdb[6] = layer;
        *(unsigned short *)&cdb[8] = 0x0408;
        *(unsigned short *)&data[0] = 8;
        ret = AtapiCtrlCmd(dev, fd, 1, cdb, sizeof cdb, data, sizeof data, NULL, sense.b);
        if (ret != 0)
            return ret;
        if (sense.b[13] != 0 || sense.b[12] != 0 || sense.b[2] != 0 || sense.b[0] != 0) {
            code = AtapiCtrlGetSenseErrorCode(sense);
            if (code != 0 && dev->gen.debug)
                slogf(MLDR_SLOGC, 6, "libmldr:%s:: sense error(0x%08X)", name_OpReadDvdStructPhysicalInfo, code);
        } else if (info != NULL) {
            info->part_version = data[4] & 15;
            info->book_type = data[4] >> 4;
            info->layer_type = data[6] & 15;
            info->track_path = (data[6] >> 4) & 1;
            info->num_layers = (data[6] >> 5) & 3;
            info->start_sector = data[11] | data[10] << 8 | data[9] << 16 | data[8] << 24;
            info->end_sector = data[15] | data[14] << 8 | data[13] << 16 | data[12] << 24;
            info->end_sector_l0 = data[19] | data[18] << 8 | data[17] << 16 | data[16] << 24;
        }
        if (err != NULL)
            *err = code;
    }
    return ret;
}

int AtapiCtrlOpReadDvdStructBCA(struct atapi_device *dev, int *fd, unsigned char layer, unsigned char *bca,
                                unsigned *err)
{
    struct {
        unsigned char b[8];
        unsigned short len;
        unsigned char b2[2];
    } cdb;
    struct {
        unsigned short len;
        unsigned char pad[2];
        unsigned char bca[188];
    } data;
    struct atapi_sense sense;
    unsigned code = 0;
    int ret = MLDR_EINVAL;

    if (dev != NULL && fd != NULL) {
        memset(&cdb, 0, sizeof cdb);
        memset(&data, 0, sizeof data);
        memset(&sense, 0, sizeof sense);
        cdb.b[0] = 0xad;
        cdb.b[7] = 3;
        cdb.b2[0] = 0;
        cdb.b[6] = layer;
        cdb.len = 0xc000;
        data.len = 0xbc00;
        ret = AtapiCtrlCmd(dev, fd, 1, &cdb, sizeof cdb, &data, sizeof data, NULL, sense.b);
        if (ret != 0)
            return ret;
        if (sense.b[13] != 0 || sense.b[12] != 0 || sense.b[2] != 0 || sense.b[0] != 0) {
            code = AtapiCtrlGetSenseErrorCode(sense);
            if (code != 0 && dev->gen.debug)
                slogf(MLDR_SLOGC, 6, "libmldr:%s:: sense error(0x%08X)", name_OpReadDvdStructBCA, code);
        } else if (bca != NULL) {
            if (data.len < 188) {
                memset(bca, 0, 188);
                memcpy(bca, data.bca, data.len);
            } else {
                memcpy(bca, data.bca, 188);
            }
        }
        if (err != NULL)
            *err = code;
    }
    return ret;
}

int AtapiCtrlOpTestUnitReady(struct atapi_device *dev, int *fd, unsigned *err, unsigned char *sense_out)
{
    struct atapi_sense sense;
    unsigned char cdb[12];
    unsigned code = 0;
    int ret = MLDR_EINVAL;

    if (dev != NULL && fd != NULL) {
        memset(&sense, 0, sizeof sense);
        memset(cdb, 0, sizeof cdb);
        cdb[0] = 0;
        ret = AtapiCtrlCmd(dev, fd, 0, cdb, sizeof cdb, NULL, 0, NULL, sense.b);
        if (ret == 0) {
            if (sense.b[13] != 0 || sense.b[12] != 0 || sense.b[2] != 0 || sense.b[0] != 0)
                code = AtapiCtrlGetSenseErrorCode(sense);
            if (err != NULL)
                *err = code;
            if (sense_out != NULL)
                memmove(sense_out, &sense, sizeof sense);
        }
    }
    return ret;
}

int AtapiCtrlOpRequestSense(struct atapi_device *dev, int *fd, unsigned *err, unsigned char *buf)
{
    unsigned char cdb[6];
    int ret = 0;

    if (dev != NULL && fd != NULL && buf != NULL) {
        memset(buf, 0, 32);
        memset(cdb, 0, sizeof cdb);
        cdb[0] = 3;
        cdb[4] = 32;
        ret = AtapiCtrlCmd(dev, fd, 1, cdb, sizeof cdb, buf, 32, NULL, NULL);
        if (ret == 0) {
            if (err != NULL)
                *err = AtapiCtrlGetSenseErrorCode(*(struct atapi_sense *)buf);
        }
    } else {
        ret = MLDR_EINVAL;
    }
    return ret;
}

int AtapiCtrlOpMechStatus(struct atapi_device *dev, int *fd, unsigned char *status, unsigned *err)
{
    unsigned char cdb[12];
    unsigned char data[48];
    struct atapi_sense sense;
    int ret = MLDR_EINVAL;
    unsigned code = 0;

    if (dev != NULL && fd != NULL) {
        memset(cdb, 0, sizeof cdb);
        memset(data, 0, sizeof data);
        memset(&sense, 0, sizeof sense);
        cdb[0] = 0xbd;
        cdb[8] = 0;
        cdb[9] = sizeof data;
        ret = AtapiCtrlCmd(dev, fd, 1, cdb, sizeof cdb, data, sizeof data, NULL, sense.b);
        if (ret == 0) {
            if (sense.b[13] != 0 || sense.b[12] != 0 || sense.b[2] != 0 || sense.b[0] != 0) {
                code = AtapiCtrlGetSenseErrorCode(sense);
                if (code != 0 && dev->gen.debug)
                    slogf(MLDR_SLOGC, 6, "libmldr:%s:: sense error(0x%08X)", name_OpMechStatus, code);
            } else if (status != NULL) {
                memcpy(status, data, sizeof data);
            }
            if (err != NULL)
                *err = code;
        }
    }
    return ret;
}

int AtapiCtrlOpReadCapacity(struct atapi_device *dev, int *fd, unsigned *capacity, unsigned *err)
{
    unsigned char cdb[10];
    unsigned char data[8];
    struct atapi_sense sense;
    int ret = 0;
    unsigned code = 0;

    if (dev != NULL && fd != NULL) {
        memset(cdb, 0, sizeof cdb);
        memset(data, 0, sizeof data);
        memset(&sense, 0, sizeof sense);
        cdb[0] = 0x25;
        ret = AtapiCtrlCmd(dev, fd, 1, cdb, sizeof cdb, data, sizeof data, NULL, sense.b);
        if (ret == 0) {
            if (sense.b[13] != 0 || sense.b[12] != 0 || sense.b[2] != 0 || sense.b[0] != 0) {
                code = AtapiCtrlGetSenseErrorCode(sense);
                if (code != 0 && dev->gen.debug)
                    slogf(MLDR_SLOGC, 6, "libmldr:%s:: sense error(0x%08X)", name_OpReadCapacity, code);
            } else if (capacity != NULL) {
                unsigned v = *(unsigned *)data;
                unsigned short lo = v;
                unsigned short hi = v >> 16;

                *capacity = (unsigned short)(lo >> 8 | lo << 8) << 16 | (unsigned short)(hi >> 8 | hi << 8);
            }
            if (err != NULL)
                *err = code;
        }
    } else {
        ret = MLDR_EINVAL;
    }
    return ret;
}

int AtapiCtrlOpSetCdSpeed(struct atapi_device *dev, int *fd, unsigned *err, int speed)
{
    struct atapi_sense sense;
    unsigned char cdb[12];
    int ret = MLDR_EINVAL;
    unsigned code = 0;
    unsigned short kbps = speed;

    if (dev != NULL && fd != NULL) {
        memset(&sense, 0, sizeof sense);
        memset(cdb, 0, sizeof cdb);
        cdb[0] = 0xbb;
        kbps *= 176;
        cdb[2] = kbps >> 8;
        cdb[3] = kbps;
        if (dev->gen.debug)
            slogf(MLDR_SLOGC, 6, "libmldr:%s:: set speed (%d) trans(%d)", name_OpSetCdSpeed, speed, kbps);
        ret = AtapiCtrlCmd(dev, fd, 0, cdb, sizeof cdb, NULL, 0, NULL, sense.b);
        if (ret == 0) {
            if (sense.b[13] != 0 || sense.b[12] != 0 || sense.b[2] != 0 || sense.b[0] != 0)
                code = AtapiCtrlGetSenseErrorCode(sense);
            if (err != NULL)
                *err = code;
            if (code != 0 && dev->gen.debug)
                slogf(MLDR_SLOGC, 6, "libmldr:%s:: sense error(0x%08X)", name_OpSetCdSpeed, code);
        }
    }
    return ret;
}

int AtapiCtrlOpSendCmdOneByteData(struct atapi_device *dev, int *fd, unsigned *err, unsigned char op,
                                  unsigned char value, int pos)
{
    struct atapi_sense sense;
    unsigned char cdb[12];
    unsigned code = 0;
    int ret = MLDR_EINVAL;

    if (dev != NULL && fd != NULL) {
        memset(&sense, 0, sizeof sense);
        memset(cdb, 0, sizeof cdb);
        cdb[0] = op;
        if (pos <= 10)
            cdb[pos + 1] = value;
        ret = AtapiCtrlCmd(dev, fd, 0, cdb, sizeof cdb, NULL, 0, NULL, sense.b);
        if (ret == 0) {
            if (sense.b[13] != 0 || sense.b[12] != 0 || sense.b[2] != 0 || sense.b[0] != 0)
                code = AtapiCtrlGetSenseErrorCode(sense);
            if (err != NULL)
                *err = code;
        }
    }
    return ret;
}

int AtapiCtrlOpSendPreparedCmd(struct atapi_device *dev, int *fd, unsigned *err, const unsigned char *cmd)
{
    struct atapi_sense sense;
    unsigned char cdb[12];
    unsigned code = 0;
    int ret = MLDR_EINVAL;

    if (dev != NULL && fd != NULL && cmd != NULL) {
        memset(&sense, 0, sizeof sense);
        memcpy(cdb, cmd, sizeof cdb);
        ret = AtapiCtrlCmd(dev, fd, 0, cdb, sizeof cdb, NULL, 0, NULL, sense.b);
        if (ret == 0) {
            if (sense.b[13] != 0 || sense.b[12] != 0 || sense.b[2] != 0 || sense.b[0] != 0)
                code = AtapiCtrlGetSenseErrorCode(sense);
            if (err != NULL)
                *err = code;
        }
    }
    return ret;
}

int AtapiCtrlOpSendPreparedCmdDataOut(struct atapi_device *dev, int *fd, unsigned *err, const unsigned char *cmd,
                                      void *data, unsigned len)
{
    struct atapi_sense sense;
    unsigned char cdb[12];
    unsigned code = 0;
    int ret = MLDR_EINVAL;

    if (dev != NULL && fd != NULL && cmd != NULL) {
        memset(&sense, 0, sizeof sense);
        memcpy(cdb, cmd, sizeof cdb);
        if (data != NULL && len != 0)
            ret = AtapiCtrlCmd(dev, fd, 1, cdb, sizeof cdb, data, len, NULL, sense.b);
        else
            ret = AtapiCtrlCmd(dev, fd, 0, cdb, sizeof cdb, NULL, 0, NULL, sense.b);
        if (ret == 0) {
            if (sense.b[13] != 0 || sense.b[12] != 0 || sense.b[2] != 0 || sense.b[0] != 0)
                code = AtapiCtrlGetSenseErrorCode(sense);
            if (err != NULL)
                *err = code;
        }
    }
    return ret;
}

static const char name_Devctl[16] = "AtapiCtrlDevctl";
static const char name_Cmd[13] = "AtapiCtrlCmd";
static const char name_OpInquiry[19] = "AtapiCtrlOpInquiry";
static const char name_OpMediaStatus[23] = "AtapiCtrlOpMediaStatus";
static const char name_OpReadDvdStructPhysicalInfo[37] = "AtapiCtrlOpReadDvdStructPhysicalInfo";
static const char name_OpReadDvdStructBCA[28] = "AtapiCtrlOpReadDvdStructBCA";
static const char name_OpMechStatus[22] = "AtapiCtrlOpMechStatus";
static const char name_OpReadCapacity[24] = "AtapiCtrlOpReadCapacity";
static const char name_OpSetCdSpeed[22] = "AtapiCtrlOpSetCdSpeed";
