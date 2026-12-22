/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN19CSPHMOSTInfoSAEventnwEj=0x0807e738 _ZN19CSPHMOSTInfoSAEventC1Eisiiii=0x08700b78 */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");
int nextEventCounter() __asm__("FUN_08700ad0");

extern char saLock __asm__("d_09cf5e04");
extern const CHBTraceInfo eventTrace __asm__("d_09d7f3a0");
extern const char sourceFile[] __asm__("s_099b1720");
extern const char deviceInfoResponse[] __asm__("s_099b1d60");
extern const char fBlockListResponse[] __asm__("s_099b1d94");
extern const char groupAddressResponse[] __asm__("s_099b1dc8");
extern const char mostNodeCountUpdate[] __asm__("s_099b1e00");
extern const char mostCommunicationStateUpdate[] __asm__("s_099b1e38");
extern const char deviceInfoDataUpdate[] __asm__("s_099b1e78");
extern const char unknownEvent[] __asm__("s_099b1eb0");

struct DeviceInfoData {
    int m_0[1];
};

struct DeviceInfoValue5List {
    int count() const { return m_0; }
    const unsigned char &at(int index) const __asm__("FUN_08085ec0");

    int m_0;
    char m_4[12];
};

struct FBlockListValue3List {
    int count() const { return m_0; }
    const unsigned short &at(int index) const __asm__("FUN_080860a8");

    int m_0;
    char m_4[12];
};

struct CSPHMOSTInfoSAEvent {
    CSPHMOSTInfoSAEvent(int service, short id, int a, int b, int counter, int session);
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
    void putInt16(short value) __asm__("FUN_08703dcc");
    void writeInt16(const short &value) { putInt16(value); }
    void put(const DeviceInfoData &value) __asm__("FUN_090d63a4");

    char m_4[28];
    int m_kind;
    short m_type;
    char m_38[42];
};

struct CSPHMOSTInfoSAAttributes {
    char m_0[100];
    unsigned char m_mostNodeCount;
    char m_101[3];
    int m_mostCommunicationState;
    DeviceInfoData m_deviceInfoData;
    int m_mostNodeCountValid;
    int m_mostCommunicationStateValid;
    int m_deviceInfoDataValid;
    char m_124[28];
    int m_deviceInfoResult;
    unsigned short m_deviceInfoValue2;
    unsigned char m_deviceInfoValue3;
    char m_159[1];
    int m_deviceInfoValue4;
    DeviceInfoValue5List m_deviceInfoValue5;
    FBlockListValue3List m_fBlockListValue3;
    unsigned short m_groupAddressValue4;
};

class CSPHMOSTInfoSA {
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
    void onEvent(unsigned id) __asm__("FUN_090d6aa0");

private:
    const CSPHMOSTInfoSAAttributes *attributes() const { return m_attributes; }
    short id() __asm__("FUN_086fcf76");
    const char *name() __asm__("FUN_086fcfd8");
    int flag(int valid) __asm__("FUN_086fcffe");
    int send(CSPHMOSTInfoSAEvent *event) __asm__("FUN_086fe934");

    char m_4[176];
    CSPHMOSTInfoSAAttributes *m_attributes;
};

static inline CSPHMOSTInfoSAEvent *createEvent(int session, const short &id, int counter)
{
    CSPHMOSTInfoSAEvent *event = new CSPHMOSTInfoSAEvent(58, id, 0, 0, counter, session);
    if (!event)
        hbAssertFailed(621, sourceFile);
    return event;
}

void CSPHMOSTInfoSA::onEvent(unsigned id)
{
    CHBTrace trace(&eventTrace);
    if (!m_attributes)
        hbAssertFailed(612, sourceFile);
    CSPHMOSTInfoSAEvent *event = createEvent(session(id), this->id(), nextEventCounter());
    if (id == 0x80000000) {
        trace.info(deviceInfoResponse, name(), 2000);
        event->setType(4, 2000);
        event->writeInt32(attributes()->m_deviceInfoResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt32(attributes()->m_deviceInfoValue2);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt16(attributes()->m_deviceInfoValue3);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt32(attributes()->m_deviceInfoValue4);
        if (lockStatus(&saLock) != -1)
            goto fail;
        {
            const DeviceInfoValue5List &list = attributes()->m_deviceInfoValue5;
            int count = list.count();
            event->writeInt32(count);
            if (lockStatus(&saLock) != -1)
                goto fail;
            for (int i = 0; i < count; ++i) {
                short value = list.at(i);
                event->writeInt16(value);
                if (lockStatus(&saLock) != -1)
                    goto fail;
            }
        }
    } else if (id == 0x80000001) {
        trace.info(fBlockListResponse, name(), 2001);
        event->setType(4, 2001);
        event->writeInt32(attributes()->m_deviceInfoResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt32(attributes()->m_deviceInfoValue2);
        if (lockStatus(&saLock) != -1)
            goto fail;
        {
            const FBlockListValue3List &list = attributes()->m_fBlockListValue3;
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
    } else if (id == 0x80000002) {
        trace.info(groupAddressResponse, name(), 2002);
        event->setType(4, 2002);
        event->writeInt32(attributes()->m_deviceInfoResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt16(attributes()->m_deviceInfoValue3);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt32(attributes()->m_deviceInfoValue2);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt32(attributes()->m_groupAddressValue4);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0xc0000000) {
        event->setType(2, 1);
        int valid = attributes()->m_mostNodeCountValid;
        event->writeInt16(attributes()->m_mostNodeCount);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(mostNodeCountUpdate, name(), 1, flag(valid));
    } else if (id == 0xc0000001) {
        event->setType(2, 2);
        int valid = attributes()->m_mostCommunicationStateValid;
        event->writeInt32(attributes()->m_mostCommunicationState);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(mostCommunicationStateUpdate, name(), 2, flag(valid));
    } else if (id == 0xc0000002) {
        event->setType(2, 3);
        int valid = attributes()->m_deviceInfoDataValid;
        event->put(attributes()->m_deviceInfoData);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(deviceInfoDataUpdate, name(), 3, flag(valid));
    } else {
        trace.error(unknownEvent, name(), id);
        goto done;
    }
    if (!event)
        hbAssertFailed(789, sourceFile);
    if (!send(event))
        hbAssertFailed(791, sourceFile);
    return;
fail:
    if (lockStatus(&saLock) == -1)
        hbAssertFailed(798, sourceFile);
done:
    if (event)
        event->destroy();
}
