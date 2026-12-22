/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBString.h"

struct CMmeSlotInfo {
    bool operator==(const CMmeSlotInfo &other) const __asm__("FUN_08f75df8");
    CHBString name;
    int slotType;
    int slotId;
    int storageType;
    int storeId;
    int state;
};

bool CMmeSlotInfo::operator==(const CMmeSlotInfo &other) const
{
    bool equal = true;
    if (this != &other)
        equal = name == other.name && slotType == other.slotType && slotId == other.slotId
            && storageType == other.storageType && storeId == other.storeId && state == other.state;
    return equal;
}

struct CMmeStoreInfo {
    bool operator==(const CMmeStoreInfo &other) const __asm__("FUN_08f75f5c");
    CHBString name;
    int storageType;
    int storeId;
    int slotId;
    int state;
};

bool CMmeStoreInfo::operator==(const CMmeStoreInfo &other) const
{
    bool equal = true;
    if (this != &other)
        equal = name == other.name && storageType == other.storageType && storeId == other.storeId
            && slotId == other.slotId && state == other.state;
    return equal;
}
