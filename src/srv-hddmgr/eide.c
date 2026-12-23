#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <unistd.h>
#include <fcntl.h>
#include <devctl.h>
#include <sys/dcmd_cam.h>
#include "hddmgr.h"
#include "eide.h"

#define DCMD_EIDE_POWER_MODE __DIOTF(0x13, 0xd1, struct eide_pmode)
#define DCMD_EIDE_TEMPERATURE __DIOF(0x10, 7, struct eide_temp)
#define DCMD_EIDE_SMART_DATA __DIOF(0x0f, 0xe9, char[512])
#define DCMD_EIDE_SMART_STATUS __DIOF(0x0f, 0xea, int)
#define DCMD_EIDE_MODEL __DIOF(0x0f, 0xed, char[41])
#define DCMD_EIDE_SERIAL __DIOF(0x0f, 0xee, char[21])
#define DCMD_EIDE_FIRMWARE __DIOF(0x0f, 0xef, char[9])

struct eide_pmode {
    int op;
    unsigned mode;
};

struct eide_temp {
    int valid;
    int current;
    int status;
    int reserved[5];
};

const char *eidePowerModeName(unsigned mode)
{
    const char *name = "UNKNOWN";

    switch (mode) {
    case EIDE_PMODE_ACTIVE:
        name = "Active";
        break;
    case EIDE_PMODE_IDLE:
        name = "Idle";
        break;
    case EIDE_PMODE_STANDBY:
        name = "Standby";
        break;
    case EIDE_PMODE_SLEEP:
        name = "Sleep";
        break;
    }
    return name;
}

int eideClose(eide_t *eide)
{
    if (eide == NULL)
        return EINVAL;
    if (eide->fd != -1)
        close(eide->fd);
    if (eide->path != NULL)
        free(eide->path);
    eide->path = NULL;
    return EOK;
}

void eideReopen(eide_t *eide)
{
    if (eide == NULL || eide->path == NULL)
        return;
    if (eide->fd != -1)
        close(eide->fd);
    if ((eide->fd = open(eide->path, O_RDWR)) == -1) {
        eide->error = errno;
        eide->errors++;
    } else {
        eide->error = EOK;
    }
}

int eideOpen(eide_t *eide, const char *path, int retries)
{
    if (eide == NULL || path == NULL)
        return EINVAL;
    if (eide->path != NULL)
        eideClose(eide);
    memset(eide, 0, sizeof(*eide));
    eide->fd = -1;
    eide->error = EOK;
    eide->errors = 0;
    eide->retries = retries;
    eide->path = strdup(path);
    eideReopen(eide);
    if (eide->error != EOK) {
        hddMgrLogWarning(0, "Unable to open EIDE driver. error: %s", strerror(errno));
        return eide->error;
    }
    hddMgrLogInfo(0, "Opened EIDE driver at path: %s, max retries: %d", eide->path, eide->retries);
    return EOK;
}

int eideSetPowerMode(eide_t *eide, unsigned mode)
{
    struct eide_pmode req;
    unsigned m;
    int ret = EOK;
    int done;
    int i;

    if (eide == NULL)
        return EINVAL;
    if (eide->path == NULL)
        return EINVAL;
    memset(&req, 0, sizeof(req));
    switch (mode) {
    case EIDE_PMODE_IDLE:
        m = 2;
        break;
    case EIDE_PMODE_STANDBY:
        m = 3;
        break;
    case EIDE_PMODE_SLEEP:
        m = 5;
        break;
    default:
        m = 1;
        break;
    }
    req.op = 2;
    req.mode = m;
    if (hddMgrTraceLevel > 5)
        hddMgrLogInfo(0, "Setting EIDE pmode [%s].", eidePowerModeName(mode));
    done = 0;
    for (i = 0; i < eide->retries; i++) {
        if ((ret = devctl(eide->fd, DCMD_EIDE_POWER_MODE, &req, sizeof(req), NULL)) == EOK) {
            done = 1;
            break;
        }
        eideReopen(eide);
    }
    if (!done) {
        eide->error = ret;
        eide->errors++;
        hddMgrLogWarning(0, "Unable to set EIDE power mode %s (error: %s).", eidePowerModeName(mode), strerror(ret));
    }
    return ret;
}

static int eideSetApmLevel(eide_t *eide, unsigned level)
{
    struct eide_pmode req;
    int ret = EOK;
    int done = 0;
    int i;

    if (eide == NULL)
        return EINVAL;
    if (eide->path == NULL)
        return EINVAL;
    memset(&req, 0, sizeof(req));
    req.op = 2;
    req.mode = level;
    if (hddMgrTraceLevel > 5)
        hddMgrLogInfo(0, "Setting EIDE APM level %d.", level);
    for (i = 0; i < eide->retries; i++) {
        if ((ret = devctl(eide->fd, DCMD_EIDE_POWER_MODE, &req, sizeof(req), NULL)) == EOK) {
            done = 1;
            break;
        }
        eideReopen(eide);
    }
    if (!done) {
        eide->error = ret;
        eide->errors++;
        hddMgrLogWarning(0, "Unable to set EIDE APM level %d (error: %s).", level, strerror(ret));
    }
    return ret;
}

int eideGetPowerMode(eide_t *eide, unsigned *mode)
{
    struct eide_pmode req;
    unsigned m;
    int ret = EOK;
    int done;
    int i;

    if (eide == NULL)
        return EINVAL;
    if (eide->path == NULL)
        return EINVAL;
    memset(&req, 0, sizeof(req));
    req.op = 1;
    done = 0;
    for (i = 0; i < eide->retries; i++) {
        if ((ret = devctl(eide->fd, DCMD_EIDE_POWER_MODE, &req, sizeof(req), NULL)) == EOK) {
            done = 1;
            break;
        }
        eideReopen(eide);
    }
    if (!done) {
        eide->error = ret;
        eide->errors++;
        if (hddMgrTraceLevel > 6)
            hddMgrLogWarning(0, "Unable to get EIDE power mode (error: %s).", strerror(ret));
    } else {
        switch (req.mode) {
        case 0:
            m = EIDE_PMODE_STANDBY;
            break;
        case 0x80:
            m = EIDE_PMODE_IDLE;
            break;
        case 0xff:
            m = EIDE_PMODE_ACTIVE;
            break;
        default:
            m = EIDE_PMODE_UNKNOWN;
            break;
        }
        if (mode != NULL)
            *mode = m;
        if (m == EIDE_PMODE_UNKNOWN)
            ret = ENOENT;
        if (hddMgrTraceLevel > 6)
            hddMgrLogInfo(0, "Retrieved EIDE pmode: %s.", eidePowerModeName(m));
    }
    return ret;
}

int eideGetTemperature(eide_t *eide, int *temp)
{
    struct eide_temp info;
    int ret = EOK;
    int done;
    int i;

    if (eide == NULL)
        return EINVAL;
    if (eide->path == NULL)
        return EINVAL;
    memset(&info, 0, sizeof(info));
    done = 0;
    for (i = 0; i < eide->retries; i++) {
        if ((ret = devctl(eide->fd, DCMD_EIDE_TEMPERATURE, &info, sizeof(info), NULL)) == EOK) {
            done = 1;
            break;
        }
        eideReopen(eide);
    }
    if (!done) {
        eide->error = ret;
        eide->errors++;
        if (hddMgrTraceLevel > 6)
            hddMgrLogWarning(0, "Unable to get EIDE temperature (error: %s).", strerror(ret));
    } else {
        ret = -1;
        if (info.valid != 0 && info.status != -1 && info.current != 0x7fffffff) {
            if (temp != NULL)
                *temp = info.current;
            return EOK;
        }
    }
    return ret;
}

int eideReadSmartData(eide_t *eide, void *buf, unsigned size)
{
    int ret = EOK;
    int done;
    int i;

    if (eide == NULL)
        return EINVAL;
    if (eide->path == NULL)
        return EINVAL;
    if (buf == NULL || size < EIDE_SECTOR_SIZE)
        return -1;
    memset(buf, 0, EIDE_SECTOR_SIZE);
    done = 0;
    for (i = 0; i < eide->retries; i++) {
        if ((ret = devctl(eide->fd, DCMD_EIDE_SMART_DATA, buf, EIDE_SECTOR_SIZE, NULL)) == EOK) {
            done = 1;
            break;
        }
        eideReopen(eide);
    }
    if (!done) {
        eide->error = ret;
        eide->errors++;
        hddMgrLogWarning(0, "Unable to read EIDE SMART data (error: %s).", strerror(ret));
    }
    return ret;
}

int eideGetSmartStatus(eide_t *eide, int *failing)
{
    int status;
    int ret = EOK;
    int done;
    int i;

    if (eide == NULL)
        return EINVAL;
    if (eide->path == NULL)
        return EINVAL;
    status = 0;
    done = 0;
    for (i = 0; i < eide->retries; i++) {
        if ((ret = devctl(eide->fd, DCMD_EIDE_SMART_STATUS, &status, sizeof(status), NULL)) == EOK) {
            done = 1;
            break;
        }
        eideReopen(eide);
    }
    if (!done) {
        eide->error = ret;
        eide->errors++;
        hddMgrLogWarning(0, "Unable to get EIDE SMART status (error: %s).", strerror(ret));
    } else {
        if (failing != NULL)
            *failing = status == 2;
    }
    return ret;
}

int eideReadModel(eide_t *eide, char *buf, unsigned size)
{
    int ret = EOK;
    int done;
    int i;

    if (eide == NULL)
        return EINVAL;
    if (eide->path == NULL)
        return EINVAL;
    if (buf == NULL || size < EIDE_MODEL_SIZE)
        return -1;
    memset(buf, 0, EIDE_MODEL_SIZE);
    done = 0;
    for (i = 0; i < eide->retries; i++) {
        if ((ret = devctl(eide->fd, DCMD_EIDE_MODEL, buf, EIDE_MODEL_SIZE, NULL)) == EOK) {
            done = 1;
            break;
        }
        eideReopen(eide);
    }
    if (!done) {
        eide->error = ret;
        eide->errors++;
        hddMgrLogWarning(0, "Unable to read EIDE model (error: %s).", strerror(ret));
    }
    return ret;
}

int eideReadSerial(eide_t *eide, char *buf, unsigned size)
{
    int ret = EOK;
    int done;
    int i;

    if (eide == NULL)
        return EINVAL;
    if (eide->path == NULL)
        return EINVAL;
    if (buf == NULL || size < EIDE_SERIAL_SIZE)
        return -1;
    memset(buf, 0, EIDE_SERIAL_SIZE);
    done = 0;
    for (i = 0; i < eide->retries; i++) {
        if ((ret = devctl(eide->fd, DCMD_EIDE_SERIAL, buf, EIDE_SERIAL_SIZE, NULL)) == EOK) {
            done = 1;
            break;
        }
        eideReopen(eide);
    }
    if (!done) {
        eide->error = ret;
        eide->errors++;
        hddMgrLogWarning(0, "Unable to read EIDE S/N (error: %s).", strerror(ret));
    }
    return ret;
}

int eideReadFirmware(eide_t *eide, char *buf, unsigned size)
{
    int ret = EOK;
    int done;
    int i;

    if (eide == NULL)
        return EINVAL;
    if (eide->path == NULL)
        return EINVAL;
    if (buf == NULL || size < EIDE_FIRMWARE_SIZE)
        return -1;
    memset(buf, 0, EIDE_FIRMWARE_SIZE);
    done = 0;
    for (i = 0; i < eide->retries; i++) {
        if ((ret = devctl(eide->fd, DCMD_EIDE_FIRMWARE, buf, EIDE_FIRMWARE_SIZE, NULL)) == EOK) {
            done = 1;
            break;
        }
        eideReopen(eide);
    }
    if (!done) {
        eide->error = ret;
        eide->errors++;
        hddMgrLogWarning(0, "Unable to read EIDE firmvare revision (error: %s).", strerror(ret));
    }
    return ret;
}

int eideFindSmartAttr(unsigned id, const void *data, unsigned size, smart_value_t *value)
{
    const smart_attr_t *attr;
    int last;
    int i;

    if (data == NULL || size < EIDE_SECTOR_SIZE)
        return 0;
    last = SMART_ATTR_COUNT - 1;
    attr = (const smart_attr_t *)((const char *)data + 2);
    if (value == NULL)
        return 0;
    for (i = 0; i <= last; i++, attr++) {
        if (attr->id == id) {
            i = -1;
            break;
        }
    }
    if (i != -1)
        return 0;
    memset(value, 0, sizeof(*value));
    value->id = attr->id;
    value->flags = attr->flagsLow + (attr->flagsHigh << 8);
    value->value = attr->value;
    value->worst = attr->worst;
    for (i = 0; i < (int)sizeof(attr->raw); i++)
        value->raw[i] = ((unsigned char *)attr)[5 + i];
    value->reserved = attr->reserved;
    return 1;
}

int eideDiagnostics(eide_t *eide, unsigned *result)
{
    CAM_PASS_THRU cpt;
    unsigned char sense[22];
    iov_t iov[3];
    unsigned char *cdb = cpt.cam_cdb;
    int ret = EOK;
    int done;
    int i;

    if (eide == NULL)
        return EINVAL;
    if (eide->path == NULL)
        return EINVAL;
    memset(&cpt, 0, sizeof(cpt));
    cpt.cam_flags = CAM_DIR_NONE;
    cpt.cam_cdb_len = 16;
    cpt.cam_timeout = 3;
    cpt.cam_sense_len = sizeof(sense);
    cdb[0] = 0x85;
    cdb[2] = 0x20;
    cdb[1] = 6;
    cdb[14] = 0x90;
    SETIOV(&iov[0], &cpt, sizeof(cpt));
    SETIOV(&iov[1], sense, sizeof(sense));
    cpt.cam_sense_ptr = sizeof(cpt);
    done = 0;
    for (i = 0; i < eide->retries; i++) {
        if ((ret = devctlv(eide->fd, DCMD_CAM_PASS_THRU, 2, 2, iov, iov, NULL)) == EOK) {
            done = 1;
            break;
        }
        eideReopen(eide);
    }
    if (!done) {
        eide->error = ret;
        eide->errors++;
        hddMgrLogWarning(0, "Unable to execute diagnostics <error: %s>.", strerror(ret));
    } else {
        if (result != NULL)
            *result = sense[11];
        ret = EOK;
    }
    return ret;
}

int eideSmartDiagnostics(eide_t *eide, int test, unsigned *result)
{
    CAM_PASS_THRU cpt;
    unsigned char sense[22];
    iov_t iov[3];
    unsigned char *cdb = cpt.cam_cdb;
    int ret = EOK;
    int done;
    int i;

    if (eide == NULL)
        return EINVAL;
    if (eide->path == NULL)
        return EINVAL;
    memset(&cpt, 0, sizeof(cpt));
    cpt.cam_flags = CAM_DIR_NONE;
    cpt.cam_cdb_len = 16;
    cpt.cam_timeout = 3;
    cpt.cam_sense_len = sizeof(sense);
    cdb[0] = 0x85;
    cdb[1] = 6;
    cdb[14] = 0xb0;
    cdb[4] = 0xd4;
    cdb[8] = test;
    cdb[10] = 0x4f;
    cdb[12] = 0xc2;
    SETIOV(&iov[0], &cpt, sizeof(cpt));
    SETIOV(&iov[1], sense, sizeof(sense));
    cpt.cam_sense_ptr = sizeof(cpt);
    done = 0;
    for (i = 0; i < eide->retries; i++) {
        if ((ret = devctlv(eide->fd, DCMD_CAM_PASS_THRU, 2, 2, iov, iov, NULL)) == EOK) {
            done = 1;
            break;
        }
        eideReopen(eide);
    }
    if (!done) {
        eide->error = ret;
        eide->errors++;
        hddMgrLogWarning(0, "Unable to execute smart diagnostics <error: %s>.", strerror(ret));
    } else {
        ret = EIO;
        if (cpt.cam_status == CAM_REQ_CMP) {
            if (result != NULL)
                *result = sense[11];
            ret = EOK;
        }
    }
    return ret;
}

int eideReadSmartThresholds(eide_t *eide, void *buf, unsigned size)
{
    CAM_PASS_THRU cpt;
    unsigned char sense[22];
    iov_t iov[3];
    unsigned char *cdb = cpt.cam_cdb;
    int ret = EOK;
    int done;
    int i;

    if (eide == NULL)
        return EINVAL;
    if (eide->path == NULL)
        return EINVAL;
    if (buf == NULL || size < EIDE_SECTOR_SIZE)
        return EINVAL;
    memset(&cpt, 0, sizeof(cpt));
    cpt.cam_flags = CAM_DIR_IN;
    cpt.cam_cdb_len = 16;
    cpt.cam_dxfer_len = EIDE_SECTOR_SIZE;
    cpt.cam_sense_len = sizeof(sense);
    cdb[0] = 0x85;
    cdb[1] = 8;
    cdb[2] = 0x0b;
    cdb[14] = 0xb0;
    cdb[4] = 0xd1;
    cdb[10] = 0x4f;
    cdb[12] = 0xc2;
    SETIOV(&iov[0], &cpt, sizeof(cpt));
    SETIOV(&iov[1], sense, sizeof(sense));
    cpt.cam_sense_ptr = sizeof(cpt);
    SETIOV(&iov[2], buf, EIDE_SECTOR_SIZE);
    cpt.cam_data_ptr = sizeof(cpt) + sizeof(sense);
    done = 0;
    for (i = 0; i < eide->retries; i++) {
        if ((ret = devctlv(eide->fd, DCMD_CAM_PASS_THRU, 3, 3, iov, iov, NULL)) == EOK) {
            done = 1;
            break;
        }
        eideReopen(eide);
    }
    if (!done) {
        eide->error = ret;
        eide->errors++;
        hddMgrLogWarning(0, "Unable to read SMART thresholds (error: %s).", strerror(ret));
    } else {
        if (cpt.cam_status != CAM_REQ_CMP)
            ret = EIO;
        else
            ret = EOK;
    }
    return ret;
}

int eideReadSmartLog(eide_t *eide, unsigned sector, void *buf, unsigned size)
{
    CAM_PASS_THRU cpt;
    unsigned char sense[22];
    iov_t iov[3];
    unsigned char *cdb = cpt.cam_cdb;
    int ret = EOK;
    int done;
    int i;

    if (eide == NULL)
        return EINVAL;
    if (eide->path == NULL)
        return EINVAL;
    if (buf == NULL || size < EIDE_SECTOR_SIZE)
        return EINVAL;
    memset(&cpt, 0, sizeof(cpt));
    cpt.cam_flags = CAM_DIR_IN;
    cpt.cam_cdb_len = 16;
    cpt.cam_dxfer_len = EIDE_SECTOR_SIZE;
    cpt.cam_sense_len = sizeof(sense);
    cdb[0] = 0x85;
    cdb[1] = 8;
    cdb[2] = 0x0b;
    cdb[14] = 0xb0;
    cdb[4] = 0xd5;
    cdb[6] = 1;
    cdb[8] = sector;
    cdb[10] = 0x4f;
    cdb[12] = 0xc2;
    SETIOV(&iov[0], &cpt, sizeof(cpt));
    SETIOV(&iov[1], sense, sizeof(sense));
    cpt.cam_sense_ptr = sizeof(cpt);
    SETIOV(&iov[2], buf, EIDE_SECTOR_SIZE);
    cpt.cam_data_ptr = sizeof(cpt) + sizeof(sense);
    done = 0;
    for (i = 0; i < eide->retries; i++) {
        if ((ret = devctlv(eide->fd, DCMD_CAM_PASS_THRU, 3, 3, iov, iov, NULL)) == EOK) {
            done = 1;
            break;
        }
        eideReopen(eide);
    }
    if (!done) {
        eide->error = ret;
        eide->errors++;
        hddMgrLogWarning(0, "Unable to read SMART log sector #%u (error: %s).", sector, strerror(ret));
    } else {
        if (cpt.cam_status != CAM_REQ_CMP)
            ret = EIO;
        else
            ret = EOK;
    }
    return ret;
}

int eideIdentify(eide_t *eide, void *buf, unsigned size)
{
    CAM_PASS_THRU cpt;
    unsigned char sense[22];
    iov_t iov[3];
    unsigned char *cdb = cpt.cam_cdb;
    int ret = EOK;
    int done;
    int i;

    if (eide == NULL)
        return EINVAL;
    if (eide->path == NULL)
        return EINVAL;
    if (buf == NULL || size < EIDE_SECTOR_SIZE)
        return EINVAL;
    memset(&cpt, 0, sizeof(cpt));
    cpt.cam_flags = CAM_DIR_IN;
    cpt.cam_cdb_len = 16;
    cpt.cam_dxfer_len = EIDE_SECTOR_SIZE;
    cpt.cam_sense_len = sizeof(sense);
    cdb[0] = 0x85;
    cdb[1] = 8;
    cdb[2] = 0x0b;
    cdb[14] = 0xec;
    cdb[4] = 0;
    cdb[6] = 0;
    cdb[8] = 0;
    cdb[10] = 0;
    cdb[12] = 0;
    SETIOV(&iov[0], &cpt, sizeof(cpt));
    SETIOV(&iov[1], sense, sizeof(sense));
    cpt.cam_sense_ptr = sizeof(cpt);
    SETIOV(&iov[2], buf, EIDE_SECTOR_SIZE);
    cpt.cam_data_ptr = sizeof(cpt) + sizeof(sense);
    done = 0;
    for (i = 0; i < eide->retries; i++) {
        if ((ret = devctlv(eide->fd, DCMD_CAM_PASS_THRU, 3, 3, iov, iov, NULL)) == EOK) {
            done = 1;
            break;
        }
        eideReopen(eide);
    }
    if (!done) {
        eide->error = ret;
        eide->errors++;
        hddMgrLogWarning(0, "Unable to read Device Identification sector (error: %s).", strerror(ret));
    } else {
        if (cpt.cam_status != CAM_REQ_CMP)
            ret = EIO;
        else
            ret = EOK;
    }
    return ret;
}

int eideGetApmLevel(eide_t *eide, int *level)
{
    unsigned char data[EIDE_SECTOR_SIZE];
    int ret;

    if (eide == NULL)
        return EINVAL;
    if ((ret = eideIdentify(eide, data, sizeof(data))) == EOK && level != NULL)
        *level = data[182] + data[183];
    return ret;
}
