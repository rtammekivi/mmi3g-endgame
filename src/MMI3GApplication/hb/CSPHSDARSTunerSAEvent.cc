/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN21CSPHSDARSTunerSAEventnwEj=0x0807e738 _ZN21CSPHSDARSTunerSAEventC1Eisiiii=0x08700b78 */
#include "CHBString.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");
int nextEventCounter() __asm__("FUN_08700ad0");

extern char saLock __asm__("d_09cf5e04");
extern const CHBTraceInfo eventTrace __asm__("d_09d7f800");
extern const char sourceFile[] __asm__("s_099bd760");
extern const char responseSelectStationResponse[] __asm__("s_099bdefc");
extern const char serviceProviderUpdate[] __asm__("s_099bdf3c");
extern const char electronicSerialCodeUpdate[] __asm__("s_099bdf78");
extern const char electronicSerialCodeDataModuleUpdate[] __asm__("s_099bdfb8");
extern const char serviceStatusUpdate[] __asm__("s_099be000");
extern const char serviceStatus2Update[] __asm__("s_099be038");
extern const char serviceStatus3Update[] __asm__("s_099be070");
extern const char signalQualityUpdate[] __asm__("s_099be0a8");
extern const char selectedStationUpdate[] __asm__("s_099be0e0");
extern const char stationListUpdate[] __asm__("s_099be11c");
extern const char categoryListUpdate[] __asm__("s_099be154");
extern const char radioTextUpdate[] __asm__("s_099be18c");
extern const char detectedDeviceUpdate[] __asm__("s_099be1c0");
extern const char unknownEvent[] __asm__("s_099be1f8");

struct ServiceStatus {
    int m_0[5];
};

struct ServiceStatus2 {
    int m_0[7];
};

struct ServiceStatus3 {
    int m_0[8];
};

struct SignalQuality {
    int m_0[3];
};

struct SelectedStation {
    int m_0[5];
};

struct CategoryListItem;

struct RadioText {
    int m_0[8];
};

struct StationListList {
    int count() const { return m_0; }
    const SelectedStation &at(int index) const __asm__("FUN_0892b644");

    int m_0;
    char m_4[28];
};

struct CategoryListList {
    int count() const { return m_0; }
    const CategoryListItem &at(int index) const __asm__("FUN_0892b60c");

    int m_0;
    char m_4[20];
};

struct CSPHSDARSTunerSAEvent {
    CSPHSDARSTunerSAEvent(int service, short id, int a, int b, int counter, int session);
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
    void putString(const CHBString &value) __asm__("FUN_08700aa8");
    void put(const ServiceStatus &value) __asm__("FUN_090f308c");
    void put(const ServiceStatus2 &value) __asm__("FUN_090f3130");
    void put(const ServiceStatus3 &value) __asm__("FUN_090f31f4");
    void put(const SignalQuality &value) __asm__("FUN_090f32c8");
    void put(const SelectedStation &value) __asm__("FUN_090f2d38");
    void put(const CategoryListItem &value) __asm__("FUN_090f2e40");
    void put(const RadioText &value) __asm__("FUN_090f2f04");

    char m_4[28];
    int m_kind;
    short m_type;
    char m_38[42];
};

struct CSPHSDARSTunerSAAttributes {
    char m_0[100];
    int m_serviceProvider;
    CHBString m_electronicSerialCode;
    CHBString m_electronicSerialCodeDataModule;
    ServiceStatus m_serviceStatus;
    ServiceStatus2 m_serviceStatus2;
    ServiceStatus3 m_serviceStatus3;
    SignalQuality m_signalQuality;
    SelectedStation m_selectedStation;
    StationListList m_stationList;
    CategoryListList m_categoryList;
    RadioText m_radioText;
    int m_detectedDevice;
    int m_serviceProviderValid;
    int m_electronicSerialCodeValid;
    int m_serviceStatusValid;
    int m_selectedStationValid;
    int m_stationListValid;
    int m_categoryListValid;
    int m_radioTextValid;
    int m_detectedDeviceValid;
    int m_signalQualityValid;
    int m_serviceStatus2Valid;
    int m_serviceStatus3Valid;
    int m_electronicSerialCodeDataModuleValid;
    char m_364[4];
    int m_responseSelectStationResult;
};

class CSPHSDARSTunerSA {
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
    void onEvent(unsigned id) __asm__("FUN_090f3964");

private:
    const CSPHSDARSTunerSAAttributes *attributes() const { return m_attributes; }
    short id() __asm__("FUN_086fcf76");
    const char *name() __asm__("FUN_086fcfd8");
    int flag(int valid) __asm__("FUN_086fcffe");
    int send(CSPHSDARSTunerSAEvent *event) __asm__("FUN_086fe934");

    char m_4[176];
    CSPHSDARSTunerSAAttributes *m_attributes;
};

static inline CSPHSDARSTunerSAEvent *createEvent(int session, const short &id, int counter)
{
    CSPHSDARSTunerSAEvent *event = new CSPHSDARSTunerSAEvent(44, id, 0, 0, counter, session);
    if (!event)
        hbAssertFailed(1200, sourceFile);
    return event;
}

void CSPHSDARSTunerSA::onEvent(unsigned id)
{
    CHBTrace trace(&eventTrace);
    if (!m_attributes)
        hbAssertFailed(1191, sourceFile);
    CSPHSDARSTunerSAEvent *event = createEvent(session(id), this->id(), nextEventCounter());
    if (id == 0x80000000) {
        trace.info(responseSelectStationResponse, name(), 2000);
        event->setType(4, 2000);
        event->writeInt32(attributes()->m_responseSelectStationResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0xc0000000) {
        event->setType(2, 1);
        int valid = attributes()->m_serviceProviderValid;
        event->writeInt32(attributes()->m_serviceProvider);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(serviceProviderUpdate, name(), 1, flag(valid));
    } else if (id == 0xc0000001) {
        event->setType(2, 2);
        int valid = attributes()->m_electronicSerialCodeValid;
        event->putString(attributes()->m_electronicSerialCode);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(electronicSerialCodeUpdate, name(), 2, flag(valid));
    } else if (id == 0xc000000b) {
        event->setType(2, 3);
        int valid = attributes()->m_electronicSerialCodeDataModuleValid;
        event->putString(attributes()->m_electronicSerialCodeDataModule);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(electronicSerialCodeDataModuleUpdate, name(), 3, flag(valid));
    } else if (id == 0xc0000002) {
        event->setType(2, 4);
        int valid = attributes()->m_serviceStatusValid;
        event->put(attributes()->m_serviceStatus);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(serviceStatusUpdate, name(), 4, flag(valid));
    } else if (id == 0xc0000009) {
        event->setType(2, 5);
        int valid = attributes()->m_serviceStatus2Valid;
        event->put(attributes()->m_serviceStatus2);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(serviceStatus2Update, name(), 5, flag(valid));
    } else if (id == 0xc000000a) {
        event->setType(2, 6);
        int valid = attributes()->m_serviceStatus3Valid;
        event->put(attributes()->m_serviceStatus3);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(serviceStatus3Update, name(), 6, flag(valid));
    } else if (id == 0xc0000008) {
        event->setType(2, 7);
        int valid = attributes()->m_signalQualityValid;
        event->put(attributes()->m_signalQuality);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(signalQualityUpdate, name(), 7, flag(valid));
    } else if (id == 0xc0000003) {
        event->setType(2, 8);
        int valid = attributes()->m_selectedStationValid;
        event->put(attributes()->m_selectedStation);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(selectedStationUpdate, name(), 8, flag(valid));
    } else if (id == 0xc0000004) {
        event->setType(2, 9);
        int valid = attributes()->m_stationListValid;
        const StationListList &list = attributes()->m_stationList;
        int count = list.count();
        event->writeInt32(count);
        if (lockStatus(&saLock) != -1)
            goto fail;
        for (int i = 0; i < count; ++i) {
            event->put(list.at(i));
            if (lockStatus(&saLock) != -1)
                goto fail;
        }
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(stationListUpdate, name(), 9, flag(valid));
    } else if (id == 0xc0000005) {
        event->setType(2, 10);
        int valid = attributes()->m_categoryListValid;
        const CategoryListList &list = attributes()->m_categoryList;
        int count = list.count();
        event->writeInt32(count);
        if (lockStatus(&saLock) != -1)
            goto fail;
        for (int i = 0; i < count; ++i) {
            event->put(list.at(i));
            if (lockStatus(&saLock) != -1)
                goto fail;
        }
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(categoryListUpdate, name(), 10, flag(valid));
    } else if (id == 0xc0000006) {
        event->setType(2, 11);
        int valid = attributes()->m_radioTextValid;
        event->put(attributes()->m_radioText);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(radioTextUpdate, name(), 11, flag(valid));
    } else if (id == 0xc0000007) {
        event->setType(2, 12);
        int valid = attributes()->m_detectedDeviceValid;
        event->writeInt32(attributes()->m_detectedDevice);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(detectedDeviceUpdate, name(), 12, flag(valid));
    } else {
        trace.error(unknownEvent, name(), id);
        goto done;
    }
    if (!event)
        hbAssertFailed(1443, sourceFile);
    if (!send(event))
        hbAssertFailed(1445, sourceFile);
    return;
fail:
    if (lockStatus(&saLock) == -1)
        hbAssertFailed(1452, sourceFile);
done:
    if (event)
        event->destroy();
}
