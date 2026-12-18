/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN14TemperatureMsgC1ERK15MldrTemperature=0x08064f28 _ZN12DriveInfoMsgC1ERK13MldrDriveInfo=0x08064d68 _ZN11SlotInfoMsgC1ERK12MldrSlotInfo=0x08065090 */
extern "C" void *memcpy(void *d, const void *s, unsigned n);

struct MldrSlotInfo {
    unsigned char count;
    unsigned char current;
    int status[10];
};

struct MldrDriveInfo {
    unsigned char slots;
    int id;
    char vendorId[9];
    char productId[17];
    char productVersion[5];
    char vendorSpecific[21];
    char vendorSpecificAdditional[128];
};

struct MldrTemperature {
    int status;
    int value;
    int highest;
    int lowest;
};

struct TemperatureMsg {
    TemperatureMsg(const MldrTemperature &t);
    MldrTemperature m_temperature;
};

TemperatureMsg::TemperatureMsg(const MldrTemperature &t)
{
    m_temperature.value = t.value;
    m_temperature.highest = t.highest;
    m_temperature.lowest = t.lowest;
    m_temperature.status = t.status;
}

struct DriveInfoMsg {
    DriveInfoMsg(const MldrDriveInfo &d);
    MldrDriveInfo m_info;
};

DriveInfoMsg::DriveInfoMsg(const MldrDriveInfo &d)
{
    m_info.slots = d.slots;
    m_info.id = d.id;
    memcpy(m_info.vendorId, d.vendorId, sizeof(m_info.vendorId));
    memcpy(m_info.productId, d.productId, sizeof(m_info.productId));
    memcpy(m_info.productVersion, d.productVersion, sizeof(m_info.productVersion));
    memcpy(m_info.vendorSpecific, d.vendorSpecific, sizeof(m_info.vendorSpecific));
    memcpy(m_info.vendorSpecificAdditional, d.vendorSpecificAdditional, sizeof(m_info.vendorSpecificAdditional));
}

struct SlotInfoMsg {
    SlotInfoMsg(const MldrSlotInfo &s);
    MldrSlotInfo m_info;
};

SlotInfoMsg::SlotInfoMsg(const MldrSlotInfo &s)
{
    m_info.count = s.count;
    m_info.current = s.current;
    memcpy(m_info.status, s.status, sizeof(m_info.status));
}
