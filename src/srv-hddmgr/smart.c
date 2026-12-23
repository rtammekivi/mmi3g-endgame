#include <string.h>
#include <stdio.h>
#include <errno.h>
#include "hddmgr.h"
#include "smart.h"

static const char *const loadRatio = "Loaded/PowerOn hours ratio";
static const char *const vendorSeagate = "st";
static const char *const vendorHitachi = "he";
static const char *const vendorToshiba = "toshiba";

extern unsigned char smartData[EIDE_SECTOR_SIZE] __asm__("d_08056e7c");

int smartReadAttr(unsigned id, void *raw, unsigned format, unsigned *value, const void *data, unsigned size)
{
    unsigned char *out = raw;
    smart_value_t attr;
    int i;

    if (data == NULL)
        return 0;
    if (!eideFindSmartAttr(id, data, size, &attr))
        return 0;
    if (raw != NULL) {
        switch (format) {
        case SMART_RAW_32:
        default:
            *(unsigned *)raw = attr.words[0];
            break;
        case SMART_RAW_24:
            *(unsigned *)raw = attr.words[0] & 0xffffff;
            break;
        case SMART_RAW_BYTES:
            for (i = 5; i >= 0; i--)
                out[i] = attr.raw[i];
            break;
        case SMART_ATTRIBUTE:
            out[0] = attr.id;
            out[1] = attr.flags;
            out[2] = attr.flags >> 8;
            out[3] = attr.value;
            out[4] = attr.worst;
            for (i = 0; i < 6; i++)
                out[5 + i] = attr.raw[i];
            out[11] = attr.reserved;
            break;
        }
    }
    if (value != NULL)
        *value = attr.value;
    return 1;
}

int smartReadInfo(eide_t *eide, smart_info_t *info)
{
    unsigned char buf[48];
    smart_info_t cur;
    unsigned value;
    int missing = 0;
    int pad;
    int status;
    int data;

    if (info == NULL)
        return -1;
    memset(&cur, -1, sizeof(cur));
    if (eideReadModel(eide, (char *)buf, sizeof(buf)) != EOK) {
        info->vendor = DRIVE_UNKNOWN;
        hddMgrLogError(0, "Unable to detrmine drive model.", buf);
    } else {
        buf[sizeof(buf) - 1] = 0;
        strlwr((char *)buf);
        if (strncmp((char *)buf, vendorToshiba, 7) == 0) {
            info->vendor = DRIVE_TOSHIBA;
        } else if (strncmp((char *)buf, vendorHitachi, 2) == 0) {
            info->vendor = DRIVE_HITACHI;
        } else if (strncmp((char *)buf, vendorSeagate, 2) == 0) {
            info->vendor = DRIVE_SEAGATE;
        } else {
            info->vendor = DRIVE_GENERIC;
            hddMgrLogError(0, "Unable to detrmine drive vendor for <%s> - assuming generic SMART parameters set.", buf);
        }
    }
    data = eideReadSmartData(eide, smartData, sizeof(smartData));
    status = eideGetSmartStatus(eide, &cur.failing);
    if (status != EOK && data != EOK)
        return -3;
    if (data != EOK && cur.failing == 1)
        return -4;
    if (status != EOK || data != EOK)
        return -2;
    if (!smartReadAttr(4, &cur.startStop, SMART_RAW_32, NULL, smartData, sizeof(smartData)))
        missing++;
    if (!smartReadAttr(5, &cur.reallocated, SMART_RAW_32, NULL, smartData, sizeof(smartData)))
        missing++;
    if (!smartReadAttr(9, &cur.powerOnHours, SMART_RAW_32, NULL, smartData, sizeof(smartData)))
        missing++;
    else if (info->vendor == DRIVE_HITACHI)
        cur.powerOnHours /= 60;
    if (info->vendor == DRIVE_HITACHI) {
        if (!smartReadAttr(0xe6, &cur.loadedHours, SMART_RAW_32, NULL, smartData, sizeof(smartData)))
            missing++;
        else
            cur.loadedHours /= 60;
    } else {
        if (!smartReadAttr(0xde, &cur.loadedHours, SMART_RAW_32, NULL, smartData, sizeof(smartData)))
            missing++;
    }
    if (!smartReadAttr(0x0c, &cur.powerCycle, SMART_RAW_32, NULL, smartData, sizeof(smartData)))
        missing++;
    value = info->vendor == DRIVE_HITACHI ? SMART_RAW_24 : SMART_RAW_32;
    if (!smartReadAttr(0xc1, &cur.loadCycle, value, NULL, smartData, sizeof(smartData)))
        missing++;
    if (!smartReadAttr(0xc0, &cur.powerOffRetract, SMART_RAW_32, NULL, smartData, sizeof(smartData)))
        missing++;
    if (!smartReadAttr(3, &cur.spinUpTime, SMART_RAW_32, NULL, smartData, sizeof(smartData)))
        missing++;
    if (!smartReadAttr(10, &cur.spinRetry, SMART_RAW_32, NULL, smartData, sizeof(smartData)))
        missing++;
    if (!smartReadAttr(0xc5, &cur.pendingSector, SMART_RAW_32, NULL, smartData, sizeof(smartData)))
        missing++;
    if (!smartReadAttr(1, NULL, SMART_RAW_32, &cur.readError, smartData, sizeof(smartData)))
        missing++;
    if (!smartReadAttr(2, NULL, SMART_RAW_32, &cur.throughput, smartData, sizeof(smartData)))
        missing++;
    if (!smartReadAttr(7, NULL, SMART_RAW_32, &cur.seekError, smartData, sizeof(smartData)))
        missing++;
    if (!smartReadAttr(8, NULL, SMART_RAW_32, &cur.seekTime, smartData, sizeof(smartData)))
        missing++;
    if (info->vendor == DRIVE_SEAGATE) {
        if (!smartReadAttr(0xc2, buf, SMART_ATTRIBUTE, NULL, smartData, sizeof(smartData))) {
            missing++;
        } else {
            cur.temp = buf[4];
            if (cur.temp & 0x80)
                cur.temp |= 0xffffff00;
            cur.temp *= 10;
            cur.maxTemp = buf[9];
            if (cur.maxTemp & 0x80)
                cur.maxTemp |= 0xffffff00;
            cur.maxTemp *= 10;
        }
    } else {
        if (!smartReadAttr(0xc2, buf, SMART_RAW_BYTES, NULL, smartData, sizeof(smartData))) {
            missing++;
        } else {
            cur.temp = buf[5] << 8 | buf[4];
            if (cur.temp & 0x8000)
                cur.temp |= 0xffff0000;
            cur.temp *= 10;
            cur.maxTemp = buf[3] << 8 | buf[2];
            if (cur.maxTemp & 0x8000)
                cur.maxTemp |= 0xffff0000;
            cur.maxTemp *= 10;
        }
    }
    if (cur.loadedHours != -1 && cur.powerOnHours != -1) {
        if (cur.powerOnHours != 0) {
            if (cur.loadedHours >= cur.powerOnHours) {
                hddMgrLogInfo(1, "%s: 1.0", loadRatio);
            } else {
                value = cur.loadedHours * 1000 / cur.powerOnHours;
                pad = value > 99 ? 0 : value > 9 ? 1 : 2;
                strcpy((char *)buf, "00000000");
                sprintf((char *)buf + pad, "%u", value);
                hddMgrLogInfo(1, "%s: 0.%s", loadRatio, buf);
            }
        } else {
            hddMgrLogInfo(1, "%s: not estimated (PowerOnHours = 0).", loadRatio);
        }
    } else {
        hddMgrLogInfo(1, "Can't estimate %s. Descriptor(s) not available ...", loadRatio);
    }
    cur.timestamp = getTimestamp();
    memcpy(info, &cur, sizeof(cur));
    return missing;
}

int smartCheckAbove(unsigned warn, unsigned crit, unsigned value, unsigned warnBit, unsigned critBit, unsigned *alarms)
{
    int ret = 0;

    if (alarms == NULL)
        return ret;
    if (warn != 0) {
        if (value != -1) {
            if (value >= crit)
                *alarms |= warnBit + critBit;
            else if (value >= warn)
                *alarms |= warnBit;
            else
                *alarms &= ~(warnBit + critBit);
            return 1;
        } else {
            ret = 0;
        }
    }
    return ret;
}

int smartCheckBelow(unsigned warn, unsigned crit, unsigned value, unsigned warnBit, unsigned critBit, unsigned *alarms)
{
    int ret = 0;

    if (alarms == NULL)
        return ret;
    if (warn != 0) {
        if (value != -1) {
            if (value < crit)
                *alarms |= warnBit + critBit;
            else if (value < warn)
                *alarms |= warnBit;
            else
                *alarms &= ~(warnBit + critBit);
            return 1;
        } else {
            ret = 0;
        }
    }
    return ret;
}

int smartCheckLimits(smart_info_t *info, int *failing)
{
    int missing = 0;
    unsigned alarms = 0;

    if (info == NULL)
        return -1;
    if (!smartCheckAbove(hddMgrCfg.startStop.warn, hddMgrCfg.startStop.crit, info->startStop, 0x1000000, 0x10000, &alarms))
        missing++;
    if (!smartCheckAbove(hddMgrCfg.reallocated.warn, hddMgrCfg.reallocated.crit, info->reallocated, 0x2000000, 0x20000, &alarms))
        missing++;
    if (!smartCheckAbove(hddMgrCfg.powerOnHours.warn, hddMgrCfg.powerOnHours.crit, info->powerOnHours, 0x4000000, 0x40000, &alarms))
        missing++;
    if (!smartCheckAbove(hddMgrCfg.loadedHours.warn, hddMgrCfg.loadedHours.crit, info->loadedHours, 0x8000000, 0x80000, &alarms))
        missing++;
    if (!smartCheckAbove(hddMgrCfg.powerCycle.warn, hddMgrCfg.powerCycle.crit, info->powerCycle, 0x10000000, 0x100000, &alarms))
        missing++;
    if (!smartCheckAbove(hddMgrCfg.loadCycle.warn, hddMgrCfg.loadCycle.crit, info->loadCycle, 0x20000000, 0x200000, &alarms))
        missing++;
    if (!smartCheckAbove(hddMgrCfg.powerOffRetract.warn, hddMgrCfg.powerOffRetract.crit, info->powerOffRetract, 0x40000000, 0x400000, &alarms))
        missing++;
    if (!smartCheckAbove(hddMgrCfg.spinUpTime.warn, hddMgrCfg.spinUpTime.crit, info->spinUpTime, 0x800, 8, &alarms))
        missing++;
    if (!smartCheckAbove(hddMgrCfg.spinRetry.warn, hddMgrCfg.spinRetry.crit, info->spinRetry, 0x4000, 0x40, &alarms))
        missing++;
    if (!smartCheckAbove(hddMgrCfg.pendingSector.warn, hddMgrCfg.pendingSector.crit, info->pendingSector, 0x8000, 0x80, &alarms))
        missing++;
    if (!smartCheckBelow(hddMgrCfg.readError.warn, hddMgrCfg.readError.crit, info->readError, 0x200, 2, &alarms))
        missing++;
    if (!smartCheckBelow(hddMgrCfg.throughput.warn, hddMgrCfg.throughput.crit, info->throughput, 0x400, 4, &alarms))
        missing++;
    if (!smartCheckBelow(hddMgrCfg.seekError.warn, hddMgrCfg.seekError.crit, info->seekError, 0x1000, 0x10, &alarms))
        missing++;
    if (!smartCheckBelow(hddMgrCfg.seekTime.warn, hddMgrCfg.seekTime.crit, info->seekTime, 0x2000, 0x20, &alarms))
        missing++;
    if (info->failing == 1)
        alarms |= 0x80000000;
    else
        alarms &= ~0x80000000;
    info->alarms = alarms;
    if (failing != NULL)
        *failing = info->failing;
    return missing;
}
