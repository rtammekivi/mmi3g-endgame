/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CSGTVHI01ProxyC1EPKcS1_=0x08478698 _ZTV14CSGTVHI01Proxy=0x0951ddc8 _ZN8CHBProxyC2EPKcS1_iPKvPiS4_=0x080936c8 _ZN10CTVStationC1Ev=0x08474750 _ZN14CTVStationInfoC1Ev=0x08475090 _ZN13CHBByteBufferC1Ev=0x0807dd08 _ZN14CTVStationListC1Ev=0x08424b64 _ZN12CTVEventListC1Ev=0x0847516c _ZN10CTVEpgInfoC1Ev=0x084749ec _ZN16CTVTeletextStateC1Ev=0x08474888 _ZN13CTVKeyCommandC1Ev=0x084748a6 _ZN13CTVSignalInfoC1Ev=0x08474aec _ZN14CTVVersionInfoC1Ev=0x084754dc */
#pragma interface

class CHBProxy {
public:
    CHBProxy(const char *interface, const char *name, int major, const void *info, int *attributeStates, int *responseIds);
    virtual ~CHBProxy();

private:
    char m_4[96];
};

class CTVStation {
public:
    CTVStation();

private:
    int m_0[23];
};

class CTVStationInfo {
public:
    CTVStationInfo();

private:
    int m_0[8];
};

class CHBByteBuffer {
public:
    CHBByteBuffer();

private:
    int m_0[6];
};

class CTVStationList {
public:
    CTVStationList();

private:
    int m_0[6];
};

class CTVEventList {
public:
    CTVEventList();

private:
    int m_0[12];
};

class CTVEpgInfo {
public:
    CTVEpgInfo();

private:
    int m_0[18];
};

class CTVTeletextState {
public:
    CTVTeletextState();

private:
    int m_0[4];
};

class CTVKeyCommand {
public:
    CTVKeyCommand();

private:
    int m_0[2];
};

class CTVSignalInfo {
public:
    CTVSignalInfo();

private:
    int m_0[4];
};

class CTVVersionInfo {
public:
    CTVVersionInfo();

private:
    int m_0[11];
};

class CSGTVHI01Proxy : public CHBProxy {
public:
    CSGTVHI01Proxy(const char *interface, const char *name);
    virtual ~CSGTVHI01Proxy();
    static const void *info() __asm__("FUN_08478474");

private:
    CTVStation m_station;
    CTVStationInfo m_stationInfo;
    CHBByteBuffer m_teletextPage;
    char m_248[4];
    CHBByteBuffer m_teletextPages;
    char m_276[8];
    CTVStationList m_stations;
    CTVEventList m_events;
    CTVEpgInfo m_epgInfo;
    CTVTeletextState m_teletextState;
    CTVKeyCommand m_keyCommand;
    CTVSignalInfo m_signalInfo;
    CTVVersionInfo m_versionInfo;
    int m_attributeStates[24];
    int m_responseIds[1];
};

CSGTVHI01Proxy::CSGTVHI01Proxy(const char *interface, const char *name)
    : CHBProxy(interface, name, 66, info(), m_attributeStates, m_responseIds)
{
}
