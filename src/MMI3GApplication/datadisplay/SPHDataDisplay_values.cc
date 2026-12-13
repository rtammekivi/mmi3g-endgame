/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CDDAttributeListC1Ev=0x09170f58 _ZN15CDDVisibilitiesC1Ev=0x0917112c _ZN9CDDValuesC1ERKS_=0x09172e34 */

class CDDAttributeList {
public:
    CDDAttributeList();
    CDDAttributeList &operator=(const CDDAttributeList &l) __asm__("FUN_09170fb0");
    char m_0[32];
};

class CDDVisibilities {
public:
    CDDVisibilities();
    CDDVisibilities &operator=(const CDDVisibilities &v) __asm__("FUN_09171140");
    int m_visibility;
    int m_command;
};

class CDDValues {
public:
    CDDValues(const CDDValues &v);

    int m_powerState;
    CDDAttributeList m_frames;
    char m_distanceBar;
    char m_37;
    CDDVisibilities m_stateLine;
    CDDVisibilities m_list;
    CDDVisibilities m_rgi;
    int m_txBufferFreeElements;
};

CDDValues::CDDValues(const CDDValues &v)
{
    m_powerState = v.m_powerState;
    m_frames = v.m_frames;
    m_distanceBar = v.m_distanceBar;
    m_37 = v.m_37;
    m_stateLine = v.m_stateLine;
    m_list = v.m_list;
    m_rgi = v.m_rgi;
    m_txBufferFreeElements = v.m_txBufferFreeElements;
}
