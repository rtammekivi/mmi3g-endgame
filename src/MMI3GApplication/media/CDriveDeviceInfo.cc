/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBString.h"

struct CDriveDeviceInfo {
    bool operator==(const CDriveDeviceInfo &other) const __asm__("FUN_08f6fd68");
    int unused_0;
    CHBString vendor;
    CHBString product;
    CHBString revision;
    CHBString serialNumber;
    CHBString date;
    int driveType;
    CHBString firmware;
    CHBString hardware;
    CHBString loader;
    int capabilities;
};

bool CDriveDeviceInfo::operator==(const CDriveDeviceInfo &other) const
{
    bool equal = true;
    if (this != &other)
        equal = vendor == other.vendor && product == other.product && revision == other.revision
            && serialNumber == other.serialNumber && date == other.date && driveType == other.driveType
            && firmware == other.firmware && hardware == other.hardware && loader == other.loader
            && capabilities == other.capabilities;
    return equal;
}
