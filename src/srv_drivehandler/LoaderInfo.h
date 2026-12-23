#ifndef LOADERINFO_H
#define LOADERINFO_H

struct MldrDriveInfo;

struct DriveInfo {
    bool operator==(const DriveInfo &o) const __asm__("FUN_0806cbd8");
    void assign(const DriveInfo &o) __asm__("FUN_0806ccd0");
    void set(const MldrDriveInfo &info) __asm__("FUN_0806d45c");
    void init() __asm__("FUN_0806cdf4");

    char m_softwareDate[64];
    char m_softwareTime[64];
    char m_softwareVersion[64];
    int m_driveId;
    char m_vendorId[9];
    char m_vendorSpecific[21];
    char m_vendorSpecificAdditional[128];
    char m_productId[17];
    char m_productVersion[5];
    unsigned char m_slotCount;
};

struct LoaderSlots {
    bool operator==(const LoaderSlots &o) const __asm__("FUN_0806c9e4");
    void assign(const LoaderSlots &o) __asm__("FUN_0806cad4");

    unsigned char m_count;
    unsigned char m_current;
    int m_status[10];
};

struct DiscInfo {
    bool operator==(const DiscInfo &o) const __asm__("FUN_0806cafc");
    void assign(const DiscInfo &o) __asm__("FUN_0806cab4");

    int m_type;
    char m_bca[188];
};

struct LoaderTemperature {
    bool operator==(const LoaderTemperature &o) const __asm__("FUN_0806ca34");
    void assign(const LoaderTemperature &o) __asm__("FUN_0806ca5a");

    int m_status;
    int m_value;
};

struct LoaderInfo {
    enum {
        MECHANICAL = 1,
        DOOR = 2,
        DISC_STATUS = 4,
        SLOTS = 8,
        DISC = 16,
        TEMPERATURE = 32,
        ERROR_CODE = 64,
        ALL = 128
    };

    bool operator==(const LoaderInfo &o) const __asm__("FUN_0806cb30");
    void init() __asm__("FUN_0806cd9c");

    int m_mechanical;
    int m_discStatus;
    int m_door;
    LoaderSlots m_slots;
    DiscInfo m_disc;
    LoaderTemperature m_temperature;
    int m_errorCode;
    unsigned m_changed;
    unsigned char m_overflow;
};

const char *changeMaskName(int mask) __asm__("FUN_0806d514");
const char *flagName(int flag) __asm__("FUN_0806d608");
const char *mechanicalStatusName(int status) __asm__("FUN_0806d660");
const char *discStatusName(int status) __asm__("FUN_0806d708");
const char *doorStatusName(int status) __asm__("FUN_0806d7b0");
const char *slotStatusName(int status) __asm__("FUN_0806d818");
const char *discTypeName(int type) __asm__("FUN_0806d890");
const char *errorCodeName(int code) __asm__("FUN_0806d908");
const char *temperatureStatusName(int status) __asm__("FUN_0806d9a0");
const char *driveAccessName(int access) __asm__("FUN_0806da08");
const char *connectionStatusName(bool connected) __asm__("FUN_0806d5e0");

#endif
