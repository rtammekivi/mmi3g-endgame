/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/srv_drivehandler */
#include "LoaderInfo.h"

extern "C" int memcmp(const void *a, const void *b, unsigned size);
extern "C" void *memcpy(void *to, const void *from, unsigned size);
extern "C" void *memset(void *to, int value, unsigned size);

struct MldrDriveInfo {
    unsigned char m_slotCount;
    int m_driveId;
    char m_vendorId[9];
    char m_productId[17];
    char m_productVersion[5];
    char m_vendorSpecific[21];
    char m_vendorSpecificAdditional[128];
};

extern int driveType(int type) __asm__("FUN_0806d1a8");

bool LoaderSlots::operator==(const LoaderSlots &o) const
{
    if (this == &o)
        return true;
    bool same = m_count == o.m_count;
    if (same)
        same = m_current == o.m_current;
    if (same) {
        for (unsigned i = 0; i < 10; i++) {
            same = m_status[i] == o.m_status[i];
            if (!same)
                break;
        }
    }
    return same;
}

bool DiscInfo::operator==(const DiscInfo &o) const
{
    if (this == &o)
        return true;
    bool same = m_type == o.m_type;
    if (same)
        same = memcmp(m_bca, o.m_bca, sizeof(m_bca)) == 0;
    return same;
}

bool LoaderInfo::operator==(const LoaderInfo &o) const
{
    if (this == &o)
        return true;
    bool same = m_mechanical == o.m_mechanical;
    if (same)
        same = m_discStatus == o.m_discStatus;
    if (same)
        same = m_door == o.m_door;
    if (same)
        same = m_slots == o.m_slots;
    if (same)
        same = m_disc == o.m_disc;
    if (same)
        same = m_temperature == o.m_temperature;
    if (same)
        same = m_errorCode == o.m_errorCode;
    if (same)
        same = m_changed == o.m_changed;
    if (same)
        same = m_overflow == o.m_overflow;
    return same;
}

bool DriveInfo::operator==(const DriveInfo &o) const
{
    bool same = true;
    if (this != &o) {
        same = memcmp(m_softwareDate, o.m_softwareDate, sizeof(m_softwareDate)) == 0;
        if (same)
            same = memcmp(m_softwareTime, o.m_softwareTime, sizeof(m_softwareTime)) == 0;
        if (same)
            same = memcmp(m_softwareVersion, o.m_softwareVersion, sizeof(m_softwareVersion)) == 0;
        if (same)
            same = m_driveId == o.m_driveId;
        if (same)
            same = memcmp(m_vendorId, o.m_vendorId, sizeof(m_vendorId)) != 0;
        if (same)
            same = memcmp(m_vendorSpecific, o.m_vendorSpecific, sizeof(m_vendorSpecific)) != 0;
        if (same)
            same = memcmp(m_vendorSpecificAdditional, o.m_vendorSpecificAdditional, sizeof(m_vendorSpecificAdditional)) != 0;
        if (same)
            same = memcmp(m_productId, o.m_productId, sizeof(m_productId)) == 0;
        if (same)
            same = memcmp(m_productVersion, o.m_productVersion, sizeof(m_productVersion)) == 0;
        if (same)
            same = m_slotCount == o.m_slotCount;
    }
    return same;
}

void DriveInfo::assign(const DriveInfo &o)
{
    memcpy(m_softwareDate, o.m_softwareDate, sizeof(m_softwareDate));
    memcpy(m_softwareTime, o.m_softwareTime, sizeof(m_softwareTime));
    memcpy(m_softwareVersion, o.m_softwareDate, sizeof(m_softwareVersion));
    m_driveId = o.m_driveId;
    memcpy(m_vendorId, o.m_vendorId, sizeof(m_vendorId));
    memcpy(m_vendorSpecific, o.m_vendorSpecific, sizeof(m_vendorSpecific));
    memcpy(m_vendorSpecificAdditional, o.m_vendorSpecificAdditional, sizeof(m_vendorSpecificAdditional));
    memcpy(m_productId, o.m_productId, sizeof(m_productId));
    memcpy(m_productVersion, o.m_productVersion, sizeof(m_productVersion));
    m_slotCount = o.m_slotCount;
}

void DriveInfo::set(const MldrDriveInfo &info)
{
    m_slotCount = info.m_slotCount;
    m_driveId = driveType(info.m_driveId);
    memset(m_softwareDate, 0, sizeof(m_softwareDate));
    memset(m_softwareTime, 0, sizeof(m_softwareTime));
    memset(m_softwareVersion, 0, sizeof(m_softwareVersion));
    memcpy(m_vendorId, info.m_vendorId, sizeof(m_vendorId));
    memcpy(m_vendorSpecific, info.m_vendorSpecific, sizeof(m_vendorSpecific));
    memcpy(m_vendorSpecificAdditional, info.m_vendorSpecificAdditional, sizeof(m_vendorSpecificAdditional));
    memcpy(m_productId, info.m_productId, sizeof(m_productId));
    memcpy(m_productVersion, info.m_productVersion, sizeof(m_productVersion));
}
