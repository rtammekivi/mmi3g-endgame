/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
extern "C" int memcmp(const void *a, const void *b, unsigned size);
extern "C" void *memcpy(void *to, const void *from, unsigned size);
extern "C" void *memset(void *to, int value, unsigned size);

struct MldrDriveInfo {
    unsigned char m_valid;
    int m_type;
    char m_vendorId[9];
    char m_productId[17];
    char m_productVersion[5];
    char m_vendorSpecific[21];
    char m_vendorSpecificAdditional[128];
};

struct DriveInfo {
    bool operator==(const DriveInfo &o) const __asm__("FUN_0806cbd8");
    void assign(const DriveInfo &o) __asm__("FUN_0806ccd0");
    void set(const MldrDriveInfo &info) __asm__("FUN_0806d45c");

    char m_text1[64];
    char m_text2[64];
    char m_text3[64];
    int m_type;
    char m_vendorId[9];
    char m_vendorSpecific[21];
    char m_vendorSpecificAdditional[128];
    char m_productId[17];
    char m_productVersion[5];
    unsigned char m_valid;
};

struct SlotStates {
    bool operator==(const SlotStates &o) const __asm__("FUN_0806c9e4");
    unsigned char m_count;
    unsigned char m_current;
    int m_state[10];
};

struct DiscInfo {
    bool operator==(const DiscInfo &o) const __asm__("FUN_0806cafc");
    int m_type;
    char m_bca[188];
};

struct LoaderTemperature {
    bool operator==(const LoaderTemperature &o) const __asm__("FUN_0806ca34");
    int m_status;
    int m_value;
};

struct LoaderInfo {
    bool operator==(const LoaderInfo &o) const __asm__("FUN_0806cb30");
    int m_mechanical;
    int m_discStatus;
    int m_door;
    SlotStates m_slots;
    DiscInfo m_disc;
    LoaderTemperature m_temperature;
    int m_connection;
    int m_changed;
    unsigned char m_264;
};

extern int driveType(int type) __asm__("FUN_0806d1a8");

bool SlotStates::operator==(const SlotStates &o) const
{
    if (this == &o)
        return true;
    bool same = m_count == o.m_count;
    if (same)
        same = m_current == o.m_current;
    if (same) {
        for (unsigned i = 0; i < 10; i++) {
            same = m_state[i] == o.m_state[i];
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
        same = m_connection == o.m_connection;
    if (same)
        same = m_changed == o.m_changed;
    if (same)
        same = m_264 == o.m_264;
    return same;
}

bool DriveInfo::operator==(const DriveInfo &o) const
{
    bool same = true;
    if (this != &o) {
        same = memcmp(m_text1, o.m_text1, sizeof(m_text1)) == 0;
        if (same)
            same = memcmp(m_text2, o.m_text2, sizeof(m_text2)) == 0;
        if (same)
            same = memcmp(m_text3, o.m_text3, sizeof(m_text3)) == 0;
        if (same)
            same = m_type == o.m_type;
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
            same = m_valid == o.m_valid;
    }
    return same;
}

void DriveInfo::assign(const DriveInfo &o)
{
    memcpy(m_text1, o.m_text1, sizeof(m_text1));
    memcpy(m_text2, o.m_text2, sizeof(m_text2));
    memcpy(m_text3, o.m_text1, sizeof(m_text3));
    m_type = o.m_type;
    memcpy(m_vendorId, o.m_vendorId, sizeof(m_vendorId));
    memcpy(m_vendorSpecific, o.m_vendorSpecific, sizeof(m_vendorSpecific));
    memcpy(m_vendorSpecificAdditional, o.m_vendorSpecificAdditional, sizeof(m_vendorSpecificAdditional));
    memcpy(m_productId, o.m_productId, sizeof(m_productId));
    memcpy(m_productVersion, o.m_productVersion, sizeof(m_productVersion));
    m_valid = o.m_valid;
}

void DriveInfo::set(const MldrDriveInfo &info)
{
    m_valid = info.m_valid;
    m_type = driveType(info.m_type);
    memset(m_text1, 0, sizeof(m_text1));
    memset(m_text2, 0, sizeof(m_text2));
    memset(m_text3, 0, sizeof(m_text3));
    memcpy(m_vendorId, info.m_vendorId, sizeof(m_vendorId));
    memcpy(m_vendorSpecific, info.m_vendorSpecific, sizeof(m_vendorSpecific));
    memcpy(m_vendorSpecificAdditional, info.m_vendorSpecificAdditional, sizeof(m_vendorSpecificAdditional));
    memcpy(m_productId, info.m_productId, sizeof(m_productId));
    memcpy(m_productVersion, info.m_productVersion, sizeof(m_productVersion));
}
