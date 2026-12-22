/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CTunerQualityC1ERKh=0x08f6c8f4 _ZN31CAMFMTunerEngineeringAttribute0C1Ev=0x08f6c864 _ZN17CTunerPersistenceC1Ev=0x0835cd10 _ZN12CTunerValuesC1Ev=0x0807dd08 _ZN30CSGAMFMTunerEngineeringPayloadC1ERKS_=0x08445348 memcpy=0x08049910 __movstrSI12_i4=0x0804d180 */
struct CAMFMTunerEngineeringAttribute0 {
    CAMFMTunerEngineeringAttribute0();
    CAMFMTunerEngineeringAttribute0 &operator=(const CAMFMTunerEngineeringAttribute0 &v) __asm__("FUN_08f6c884");
    char m_0[32];
};

struct CTunerQuality {
    CTunerQuality(const unsigned char &quality);
    CTunerQuality &operator=(const CTunerQuality &quality) __asm__("FUN_08f6c92a");
    char m_0[8];
};

struct CTunerPersistence {
    CTunerPersistence();
    CTunerPersistence &operator=(const CTunerPersistence &data) __asm__("FUN_08444368");
    int m_0[4];
};

struct CTunerValues {
    CTunerValues();
    CTunerValues &operator=(const CTunerValues &values) __asm__("FUN_0807d6b4");
    int m_0[6];
};

class CSGAMFMTunerEngineeringPayload {
public:
    CSGAMFMTunerEngineeringPayload(const CSGAMFMTunerEngineeringPayload &payload);

private:
    CAMFMTunerEngineeringAttribute0 m_attribute0;
    int m_attribute1;
    unsigned char m_36;
    int m_40;
    unsigned char m_44;
    unsigned char m_45;
    unsigned char m_46;
    int m_48;
    int m_52;
    unsigned char m_56;
    int m_60;
    unsigned char m_64;
    CTunerQuality m_quality;
    int m_76;
    CTunerPersistence m_persistence;
    CTunerValues m_values;
};

CSGAMFMTunerEngineeringPayload::CSGAMFMTunerEngineeringPayload(const CSGAMFMTunerEngineeringPayload &payload)
    : m_quality(0xff)
{
    m_attribute0 = payload.m_attribute0;
    m_attribute1 = payload.m_attribute1;
    m_36 = payload.m_36;
    m_40 = payload.m_40;
    m_44 = payload.m_44;
    m_45 = payload.m_45;
    m_46 = payload.m_46;
    m_48 = payload.m_48;
    m_52 = payload.m_52;
    m_56 = payload.m_56;
    m_60 = payload.m_60;
    m_64 = payload.m_64;
    m_quality = payload.m_quality;
    m_76 = payload.m_76;
    m_persistence = payload.m_persistence;
    m_values = payload.m_values;
}
