/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CDeviceEntryListC1Ev=0x0879d568 _ZN16CDeviceEntryListD1Ev=0x08776dc0 _ZN15CMediaEntryListC1Ev=0x0879d8ac _ZN15CMediaEntryListD1Ev=0x0879d8cc _ZN11SMediaEntryC1ERKS_=0x0918c4fc _ZN11SMediaEntryD1Ev=0x0918c478 */
#include "CHBTrace.h"

struct SMediaEntry {
    SMediaEntry(const SMediaEntry &other);
    ~SMediaEntry();
    int hasFlag(int bit) const { return (flags >> bit) & 1; }

    unsigned long long deviceID;
    unsigned long long mediaID;
    int type;
    int m_20[3];
    unsigned flags;
    int deviceKind;
    int m_40[4];
};

class CMediaEntryList {
public:
    CMediaEntryList();
    ~CMediaEntryList();
    const SMediaEntry &operator[](int i) const __asm__("FUN_0876eeec");
    void append(const SMediaEntry &entry) __asm__("FUN_0879dc9c");
    int size() const { return m_count; }

private:
    int m_count;
    int m_4[10];
};

struct SDeviceEntry {
    int hasFlag(int bit) const { return (flags >> bit) & 1; }

    int m_0[2];
    int type;
    int m_12[2];
    unsigned flags;
};

class CDeviceEntryList {
public:
    CDeviceEntryList();
    ~CDeviceEntryList();
    const SDeviceEntry &operator[](int i) const __asm__("FUN_0876f13c");
    void append(const SDeviceEntry &entry) __asm__("FUN_0879df94");
    int size() const { return m_count; }

private:
    int m_count;
    int m_4[8];
};

struct SMediaBaseModel {
    char m_0[100];
    CMediaEntryList media;
    char m_144[168 - 144];
    CDeviceEntryList devices;
    char m_204[248 - 204];
    int mediaState;
    int m_252;
    int deviceState;
};

struct SMediaBaseEvent {
    int m_0[7];
    unsigned id;
};

class CPMMEMediaBase {
public:
#define SLOTS(n) virtual void slot##n##0(); virtual void slot##n##1(); virtual void slot##n##2(); virtual void slot##n##3(); \
    virtual void slot##n##4(); virtual void slot##n##5(); virtual void slot##n##6(); virtual void slot##n##7(); \
    virtual void slot##n##8(); virtual void slot##n##9();
    SLOTS(0) SLOTS(1) SLOTS(2)
#undef SLOTS
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void updateMedia(const CMediaEntryList &media);
    virtual void updateDevices(const CDeviceEntryList &devices);
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void onTrackSessions();
    void onEvent(const SMediaBaseEvent &event) __asm__("FUN_0879e174");
    void onMediaList() __asm__("FUN_0879dcb8");
    void onDeviceList() __asm__("FUN_0879dfb0");

private:
    int m_4[14];
    const SMediaBaseModel *m_model;
    char m_64[116 - 64];
    int m_cdcAvailable;
};

extern const CHBTraceInfo traceDeviceList __asm__("d_09cf9358");
extern const char sRemoveDevice[] __asm__("s_095fffa8");
extern const char sDeviceListSize[] __asm__("s_095fffe8");
extern const char sDeviceListInvalid[] __asm__("s_09600014");

extern const CHBTraceInfo traceMediaList __asm__("d_09cf9364");
extern const char sRemoveMedium[] __asm__("s_095fff34");
extern const char sMediaListSize[] __asm__("s_095fff54");
extern const char sMediaListInvalid[] __asm__("s_095fff80");

enum { DEVICE_TYPE_CDC = 5, LIST_STATE_VALID = 2 };
enum { DEVICE_KIND_CDC = 7 };
enum { MEDIATYPE_5 = 5, MEDIATYPE_11 = 11, MEDIATYPE_12 = 12 };

void CPMMEMediaBase::onMediaList()
{
    CHBTrace trace(&traceMediaList);
    bool isValid = m_model->mediaState == LIST_STATE_VALID;
    if (isValid) {
        const CMediaEntryList &list = m_model->media;
        CMediaEntryList media;
        for (int i = 0; i < list.size(); i++) {
            const SMediaEntry &entry = list[i];
            if (entry.deviceKind == DEVICE_KIND_CDC && m_cdcAvailable == 0) {
                trace.info(sRemoveMedium, i);
            } else if (list[i].hasFlag(4)) {
                SMediaEntry copy(entry);
                copy.type = MEDIATYPE_5;
                media.append(copy);
            } else if (list[i].hasFlag(2)) {
                SMediaEntry copy(entry);
                copy.type = MEDIATYPE_11;
                media.append(copy);
            } else if (list[i].hasFlag(1)) {
                SMediaEntry copy(entry);
                copy.type = MEDIATYPE_12;
                media.append(copy);
            } else {
                media.append(entry);
            }
        }
        if (trace.isEnabled(64))
            trace.debug(sMediaListSize, media.size());
        updateMedia(media);
    } else {
        trace.warning(sMediaListInvalid);
    }
}

void CPMMEMediaBase::onDeviceList()
{
    int cdcAvailable = 1;
    CHBTrace trace(&traceDeviceList);
    if (m_model->deviceState == LIST_STATE_VALID) {
        const CDeviceEntryList &list = m_model->devices;
        CDeviceEntryList devices;
        for (int i = 0; i < list.size(); i++) {
            const SDeviceEntry &entry = list[i];
            if (entry.hasFlag(3) && entry.type == DEVICE_TYPE_CDC) {
                trace.info(sRemoveDevice, i);
                cdcAvailable = 0;
            } else {
                devices.append(entry);
            }
        }
        if (trace.isEnabled(64))
            trace.debug(sDeviceListSize, devices.size());
        updateDevices(devices);
        if (cdcAvailable != m_cdcAvailable) {
            m_cdcAvailable = cdcAvailable;
            onMediaList();
        }
    } else {
        trace.warning(sDeviceListInvalid);
    }
}

void CPMMEMediaBase::onEvent(const SMediaBaseEvent &event)
{
    switch (event.id) {
    case 0xc0000000:
        onMediaList();
        break;
    case 0xc0000002:
        onDeviceList();
        break;
    case 0xc0000004:
        onTrackSessions();
        break;
    }
}
