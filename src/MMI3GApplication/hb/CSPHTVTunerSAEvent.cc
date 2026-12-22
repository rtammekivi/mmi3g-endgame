/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN18CSPHTVTunerSAEventnwEj=0x0807e738 _ZN18CSPHTVTunerSAEventC1Eisiiii=0x08700b78 */
#include "CHBString.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");
int nextEventCounter() __asm__("FUN_08700ad0");

extern char saLock __asm__("d_09cf5e04");
extern const CHBTraceInfo eventTrace __asm__("d_09d80020");
extern const char sourceFile[] __asm__("s_099cdd18");
extern const char selectServiceResponse[] __asm__("s_099cef0c");
extern const char selectNextServiceResponse[] __asm__("s_099cef44");
extern const char switchSourceResponse[] __asm__("s_099cef80");
extern const char getEPGDetailDataResponse[] __asm__("s_099cefb8");
extern const char startAutostoreResponse[] __asm__("s_099ceff4");
extern const char stopAutostoreResponse[] __asm__("s_099cf02c");
extern const char tunerStateUpdate[] __asm__("s_099cf064");
extern const char serviceListUpdate[] __asm__("s_099cf098");
extern const char selectedServiceUpdate[] __asm__("s_099cf0d0");
extern const char selectedSourceUpdate[] __asm__("s_099cf10c");
extern const char tVNormAreaUpdate[] __asm__("s_099cf144");
extern const char audioFormatUpdate[] __asm__("s_099cf178");
extern const char videoFormatUpdate[] __asm__("s_099cf1b0");
extern const char muteStateUpdate[] __asm__("s_099cf1e8");
extern const char terminalModeUpdate[] __asm__("s_099cf21c");
extern const char screenModeTTUpdate[] __asm__("s_099cf254");
extern const char keyPanelStateUpdate[] __asm__("s_099cf28c");
extern const char diversityStateUpdate[] __asm__("s_099cf2c4");
extern const char tVNormListUpdate[] __asm__("s_099cf2fc");
extern const char tVNormAreaSubListUpdate[] __asm__("s_099cf330");
extern const char aV1NormUpdate[] __asm__("s_099cf36c");
extern const char aV2NormUpdate[] __asm__("s_099cf3a0");
extern const char ePGModeUpdate[] __asm__("s_099cf3d4");
extern const char ePGListDataUpdate[] __asm__("s_099cf408");
extern const char ePGDetailDataUpdate[] __asm__("s_099cf440");
extern const char ePGProgressUpdate[] __asm__("s_099cf478");
extern const char presetKeyPanelUpdate[] __asm__("s_099cf4b0");
extern const char typeDescrUpdate[] __asm__("s_099cf4e8");
extern const char fBlockKeyUpdate[] __asm__("s_099cf51c");
extern const char eWSInfoListUpdate[] __asm__("s_099cf550");
extern const char autostoreRunningUpdate[] __asm__("s_099cf588");
extern const char autostoreProgressUpdate[] __asm__("s_099cf5c4");
extern const char unknownEvent[] __asm__("s_099cf600");

struct SelectedService {
    int m_0[20];
};

struct EPGDetailData {
    int m_0[20];
};

struct ServiceItem;

struct ServiceList {
    int count() const { return m_0; }
    const ServiceItem &at(int index) const __asm__("FUN_08945b30");

    int m_0;
    char m_4[24];
};

struct TVNormList {
    int count() const { return m_0; }
    const int &at(int index) const __asm__("FUN_080a0610");

    int m_0;
    char m_4[12];
};

struct EPGListDataItem;

struct EPGListDataList {
    int count() const { return m_0; }
    const EPGListDataItem &at(int index) const __asm__("FUN_0911b318");

    int m_0;
    char m_4[36];
};

struct EWSInfoItem;

struct EWSInfoList {
    int count() const { return m_0; }
    const EWSInfoItem &at(int index) const __asm__("FUN_0911b350");

    int m_0;
    char m_4[40];
};

struct CSPHTVTunerSAEvent {
    CSPHTVTunerSAEvent(int service, short id, int a, int b, int counter, int session);
    void *operator new(unsigned size) throw();
    virtual void destroyInPlace();
    virtual void destroy();
    void setType(int kind, short type)
    {
        m_kind = kind;
        m_type = type;
    }
    void putInt32(int value) __asm__("FUN_08700a80");
    template <class T> void writeInt32(const T &value) { putInt32(value); }
    void put(const ServiceItem &value) __asm__("FUN_0911a1b4");
    void put(const SelectedService &value) __asm__("FUN_0911a26c");
    void put(const EPGListDataItem &value) __asm__("FUN_0911a514");
    void put(const EPGDetailData &value) __asm__("FUN_0911a750");
    void putByte(char value) __asm__("FUN_090c11b8");
    void putString(const CHBString &value) __asm__("FUN_08700aa8");
    void put(const EWSInfoItem &value) __asm__("FUN_0911b388");
    void putBool(int value) __asm__("FUN_09052b14");
    template <class T> void writeBool(const T &value) { putBool(value); }

    char m_4[28];
    int m_kind;
    short m_type;
    char m_38[42];
};

struct CSPHTVTunerSAAttributes {
    char m_0[100];
    int m_tunerState;
    ServiceList m_serviceList;
    SelectedService m_selectedService;
    int m_selectedSource;
    int m_tVNormArea;
    int m_audioFormat;
    int m_videoFormat;
    int m_muteState;
    int m_terminalMode;
    int m_screenModeTT;
    int m_keyPanelState;
    int m_diversityState;
    TVNormList m_tVNormList;
    TVNormList m_tVNormAreaSubList;
    int m_aV1Norm;
    int m_aV2Norm;
    int m_ePGMode;
    EPGListDataList m_ePGListData;
    EPGDetailData m_ePGDetailData;
    char m_ePGProgress;
    int m_presetKeyPanel;
    CHBString m_typeDescr;
    unsigned short m_fBlockKey;
    EWSInfoList m_eWSInfoList;
    int m_autostoreRunning;
    char m_autostoreProgress;
    int m_tunerStateValid;
    int m_serviceListValid;
    int m_selectedServiceValid;
    int m_selectedSourceValid;
    int m_tVNormAreaValid;
    int m_audioFormatValid;
    int m_terminalModeValid;
    int m_keyPanelStateValid;
    int m_diversityStateValid;
    int m_tVNormAreaSubListValid;
    int m_aV1NormValid;
    int m_aV2NormValid;
    int m_tVNormListValid;
    int m_ePGModeValid;
    int m_ePGProgressValid;
    int m_ePGListDataValid;
    int m_ePGDetailDataValid;
    int m_muteStateValid;
    int m_screenModeTTValid;
    int m_videoFormatValid;
    int m_presetKeyPanelValid;
    int m_typeDescrValid;
    int m_fBlockKeyValid;
    int m_eWSInfoListValid;
    int m_autostoreRunningValid;
    int m_autostoreProgressValid;
    char m_584[4];
    int m_selectServiceResult;
};

class CSPHTVTunerSA {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual int session(unsigned id);
    void onEvent(unsigned id) __asm__("FUN_0911b470");

private:
    const CSPHTVTunerSAAttributes *attributes() const { return m_attributes; }
    short id() __asm__("FUN_086fcf76");
    const char *name() __asm__("FUN_086fcfd8");
    int flag(int valid) __asm__("FUN_086fcffe");
    int send(CSPHTVTunerSAEvent *event) __asm__("FUN_086fe934");

    char m_4[176];
    CSPHTVTunerSAAttributes *m_attributes;
};

static inline CSPHTVTunerSAEvent *createEvent(int session, const short &id, int counter)
{
    CSPHTVTunerSAEvent *event = new CSPHTVTunerSAEvent(35, id, 0, 0, counter, session);
    if (!event)
        hbAssertFailed(2068, sourceFile);
    return event;
}

void CSPHTVTunerSA::onEvent(unsigned id)
{
    CHBTrace trace(&eventTrace);
    if (!m_attributes)
        hbAssertFailed(2059, sourceFile);
    CSPHTVTunerSAEvent *event = createEvent(session(id), this->id(), nextEventCounter());
    if (id == 0x80000000) {
        trace.info(selectServiceResponse, name(), 2000);
        event->setType(4, 2000);
        event->writeInt32(attributes()->m_selectServiceResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000001) {
        trace.info(selectNextServiceResponse, name(), 2001);
        event->setType(4, 2001);
        event->writeInt32(attributes()->m_selectServiceResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000002) {
        trace.info(switchSourceResponse, name(), 2002);
        event->setType(4, 2002);
        event->writeInt32(attributes()->m_selectServiceResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000003) {
        trace.info(getEPGDetailDataResponse, name(), 2003);
        event->setType(4, 2003);
        event->writeInt32(attributes()->m_selectServiceResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000004) {
        trace.info(startAutostoreResponse, name(), 2004);
        event->setType(4, 2004);
        event->writeInt32(attributes()->m_selectServiceResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000005) {
        trace.info(stopAutostoreResponse, name(), 2005);
        event->setType(4, 2005);
        event->writeInt32(attributes()->m_selectServiceResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0xc0000000) {
        event->setType(2, 1);
        int valid = attributes()->m_tunerStateValid;
        event->writeInt32(attributes()->m_tunerState);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(tunerStateUpdate, name(), 1, flag(valid));
    } else if (id == 0xc0000001) {
        event->setType(2, 2);
        int valid = attributes()->m_serviceListValid;
        {
            const ServiceList &list = attributes()->m_serviceList;
            int count = list.count();
            event->writeInt32(count);
            if (lockStatus(&saLock) != -1)
                goto fail;
            for (int i = 0; i < count; ++i) {
                event->put(list.at(i));
                if (lockStatus(&saLock) != -1)
                    goto fail;
            }
        }
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(serviceListUpdate, name(), 2, flag(valid));
    } else if (id == 0xc0000002) {
        event->setType(2, 3);
        int valid = attributes()->m_selectedServiceValid;
        event->put(attributes()->m_selectedService);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(selectedServiceUpdate, name(), 3, flag(valid));
    } else if (id == 0xc0000003) {
        event->setType(2, 4);
        int valid = attributes()->m_selectedSourceValid;
        event->writeInt32(attributes()->m_selectedSource);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(selectedSourceUpdate, name(), 4, flag(valid));
    } else if (id == 0xc0000004) {
        event->setType(2, 5);
        int valid = attributes()->m_tVNormAreaValid;
        event->writeInt32(attributes()->m_tVNormArea);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(tVNormAreaUpdate, name(), 5, flag(valid));
    } else if (id == 0xc0000005) {
        event->setType(2, 6);
        int valid = attributes()->m_audioFormatValid;
        event->writeInt32(attributes()->m_audioFormat);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(audioFormatUpdate, name(), 6, flag(valid));
    } else if (id == 0xc0000013) {
        event->setType(2, 7);
        int valid = attributes()->m_videoFormatValid;
        event->writeInt32(attributes()->m_videoFormat);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(videoFormatUpdate, name(), 7, flag(valid));
    } else if (id == 0xc0000011) {
        event->setType(2, 8);
        int valid = attributes()->m_muteStateValid;
        event->writeInt32(attributes()->m_muteState);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(muteStateUpdate, name(), 8, flag(valid));
    } else if (id == 0xc0000006) {
        event->setType(2, 9);
        int valid = attributes()->m_terminalModeValid;
        event->writeInt32(attributes()->m_terminalMode);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(terminalModeUpdate, name(), 9, flag(valid));
    } else if (id == 0xc0000012) {
        event->setType(2, 10);
        int valid = attributes()->m_screenModeTTValid;
        event->writeInt32(attributes()->m_screenModeTT);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(screenModeTTUpdate, name(), 10, flag(valid));
    } else if (id == 0xc0000007) {
        event->setType(2, 11);
        int valid = attributes()->m_keyPanelStateValid;
        event->writeInt32(attributes()->m_keyPanelState);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(keyPanelStateUpdate, name(), 11, flag(valid));
    } else if (id == 0xc0000008) {
        event->setType(2, 12);
        int valid = attributes()->m_diversityStateValid;
        event->writeInt32(attributes()->m_diversityState);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(diversityStateUpdate, name(), 12, flag(valid));
    } else if (id == 0xc000000c) {
        event->setType(2, 13);
        int valid = attributes()->m_tVNormListValid;
        {
            const TVNormList &list = attributes()->m_tVNormList;
            int count = list.count();
            event->writeInt32(count);
            if (lockStatus(&saLock) != -1)
                goto fail;
            for (int i = 0; i < count; ++i) {
                event->putInt32(list.at(i));
                if (lockStatus(&saLock) != -1)
                    goto fail;
            }
        }
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(tVNormListUpdate, name(), 13, flag(valid));
    } else if (id == 0xc0000009) {
        event->setType(2, 14);
        int valid = attributes()->m_tVNormAreaSubListValid;
        {
            const TVNormList &list = attributes()->m_tVNormAreaSubList;
            int count = list.count();
            event->writeInt32(count);
            if (lockStatus(&saLock) != -1)
                goto fail;
            for (int i = 0; i < count; ++i) {
                event->putInt32(list.at(i));
                if (lockStatus(&saLock) != -1)
                    goto fail;
            }
        }
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(tVNormAreaSubListUpdate, name(), 14, flag(valid));
    } else if (id == 0xc000000a) {
        event->setType(2, 15);
        int valid = attributes()->m_aV1NormValid;
        event->writeInt32(attributes()->m_aV1Norm);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aV1NormUpdate, name(), 15, flag(valid));
    } else if (id == 0xc000000b) {
        event->setType(2, 16);
        int valid = attributes()->m_aV2NormValid;
        event->writeInt32(attributes()->m_aV2Norm);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(aV2NormUpdate, name(), 16, flag(valid));
    } else if (id == 0xc000000d) {
        event->setType(2, 17);
        int valid = attributes()->m_ePGModeValid;
        event->writeInt32(attributes()->m_ePGMode);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(ePGModeUpdate, name(), 17, flag(valid));
    } else if (id == 0xc000000f) {
        event->setType(2, 18);
        int valid = attributes()->m_ePGListDataValid;
        {
            const EPGListDataList &list = attributes()->m_ePGListData;
            int count = list.count();
            event->writeInt32(count);
            if (lockStatus(&saLock) != -1)
                goto fail;
            for (int i = 0; i < count; ++i) {
                event->put(list.at(i));
                if (lockStatus(&saLock) != -1)
                    goto fail;
            }
        }
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(ePGListDataUpdate, name(), 18, flag(valid));
    } else if (id == 0xc0000010) {
        event->setType(2, 19);
        int valid = attributes()->m_ePGDetailDataValid;
        event->put(attributes()->m_ePGDetailData);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(ePGDetailDataUpdate, name(), 19, flag(valid));
    } else if (id == 0xc000000e) {
        event->setType(2, 20);
        int valid = attributes()->m_ePGProgressValid;
        event->putByte(attributes()->m_ePGProgress);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(ePGProgressUpdate, name(), 20, flag(valid));
    } else if (id == 0xc0000014) {
        event->setType(2, 21);
        int valid = attributes()->m_presetKeyPanelValid;
        event->writeInt32(attributes()->m_presetKeyPanel);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(presetKeyPanelUpdate, name(), 21, flag(valid));
    } else if (id == 0xc0000015) {
        event->setType(2, 22);
        int valid = attributes()->m_typeDescrValid;
        event->putString(attributes()->m_typeDescr);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(typeDescrUpdate, name(), 22, flag(valid));
    } else if (id == 0xc0000016) {
        event->setType(2, 23);
        int valid = attributes()->m_fBlockKeyValid;
        event->putInt32(attributes()->m_fBlockKey);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(fBlockKeyUpdate, name(), 23, flag(valid));
    } else if (id == 0xc0000017) {
        event->setType(2, 24);
        int valid = attributes()->m_eWSInfoListValid;
        {
            const EWSInfoList &list = attributes()->m_eWSInfoList;
            int count = list.count();
            event->writeInt32(count);
            if (lockStatus(&saLock) != -1)
                goto fail;
            for (int i = 0; i < count; ++i) {
                event->put(list.at(i));
                if (lockStatus(&saLock) != -1)
                    goto fail;
            }
        }
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(eWSInfoListUpdate, name(), 24, flag(valid));
    } else if (id == 0xc0000018) {
        event->setType(2, 25);
        int valid = attributes()->m_autostoreRunningValid;
        event->writeBool(attributes()->m_autostoreRunning);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(autostoreRunningUpdate, name(), 25, flag(valid));
    } else if (id == 0xc0000019) {
        event->setType(2, 26);
        int valid = attributes()->m_autostoreProgressValid;
        event->putByte(attributes()->m_autostoreProgress);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(autostoreProgressUpdate, name(), 26, flag(valid));
    } else {
        trace.error(unknownEvent, name(), id);
        goto done;
    }
    if (!event)
        hbAssertFailed(2625, sourceFile);
    if (!send(event))
        hbAssertFailed(2627, sourceFile);
    return;
fail:
    if (lockStatus(&saLock) == -1)
        hbAssertFailed(2634, sourceFile);
done:
    if (event)
        event->destroy();
}
