/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN25CSPHProfileManagerSAEventnwEj=0x0807e738 _ZN25CSPHProfileManagerSAEventC1Eisiiii=0x08700b78 */
#include "CHBString.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");
int nextEventCounter() __asm__("FUN_08700ad0");

extern char saLock __asm__("d_09cf5e04");
extern const CHBTraceInfo eventTrace __asm__("d_09d7f760");
extern const char sourceFile[] __asm__("s_099bbe34");
extern const char newDeviceConnectedResponse[] __asm__("s_099bcdb0");
extern const char downloadToProfileResultResponse[] __asm__("s_099bcdec");
extern const char restartDownloadResultResponse[] __asm__("s_099bce30");
extern const char downloadFinishedResponse[] __asm__("s_099bce70");
extern const char deviceReconnectResponse[] __asm__("s_099bceac");
extern const char selectActiveProfileResultResponse[] __asm__("s_099bcee8");
extern const char setPINresultResponse[] __asm__("s_099bcf2c");
extern const char savePINresultResponse[] __asm__("s_099bcf64");
extern const char setProfileNameResultResponse[] __asm__("s_099bcf9c");
extern const char deleteProfilesResultResponse[] __asm__("s_099bcfdc");
extern const char moveHomeProfileResultResponse[] __asm__("s_099bd01c");
extern const char entryMeterResultResponse[] __asm__("s_099bd05c");
extern const char activeProfileUpdate[] __asm__("s_099bd098");
extern const char homeProfileUpdate[] __asm__("s_099bd0d0");
extern const char profileInfoUpdate[] __asm__("s_099bd108");
extern const char downloadCountUpdate[] __asm__("s_099bd140");
extern const char deviceConnectedUpdate[] __asm__("s_099bd178");
extern const char downloadActiveUpdate[] __asm__("s_099bd1b4");
extern const char maxLocalEntriesUpdate[] __asm__("s_099bd1ec");
extern const char maxPhoneEntriesUpdate[] __asm__("s_099bd228");
extern const char maxTopDestEntriesUpdate[] __asm__("s_099bd264");
extern const char maxPhoneCacheSizeUpdate[] __asm__("s_099bd2a0");
extern const char unknownEvent[] __asm__("s_099bd2dc");

struct ProfileInfoItem;

struct ProfileInfoList {
    int count() const { return m_0; }
    const ProfileInfoItem &at(int index) const __asm__("FUN_0883bc3c");

    int m_0;
    char m_4[36];
};

struct CSPHProfileManagerSAEvent {
    CSPHProfileManagerSAEvent(int service, short id, int a, int b, int counter, int session);
    void *operator new(unsigned size) throw();
    virtual void destroyInPlace();
    virtual void destroy();
    void setType(int kind, short type)
    {
        m_kind = kind;
        m_type = type;
    }
    void putString(const CHBString &value) __asm__("FUN_08700aa8");
    void putInt32(int value) __asm__("FUN_08700a80");
    template <class T> void writeInt32(const T &value) { putInt32(value); }
    void putInt64(long long value) __asm__("FUN_09052abc");
    template <class T> void writeInt64(const T &value) { putInt64(value); }
    void putBool(int value) __asm__("FUN_09052b14");
    template <class T> void writeBool(const T &value) { putBool(value); }
    void put(const ProfileInfoItem &value) __asm__("FUN_090f0b50");

    char m_4[28];
    int m_kind;
    short m_type;
    char m_38[42];
};

struct CSPHProfileManagerSAAttributes {
    char m_0[100];
    unsigned m_activeProfile;
    unsigned m_homeProfile;
    ProfileInfoList m_profileInfo;
    unsigned m_downloadCount;
    int m_deviceConnected;
    int m_downloadActive;
    unsigned m_maxLocalEntries;
    unsigned m_maxPhoneEntries;
    unsigned m_maxTopDestEntries;
    unsigned m_maxPhoneCacheSize;
    int m_activeProfileValid;
    int m_homeProfileValid;
    int m_profileInfoValid;
    int m_downloadCountValid;
    int m_deviceConnectedValid;
    int m_downloadActiveValid;
    int m_maxLocalEntriesValid;
    int m_maxPhoneEntriesValid;
    int m_maxTopDestEntriesValid;
    int m_maxPhoneCacheSizeValid;
    char m_216[40];
    CHBString m_newDeviceConnectedResult;
    int m_downloadToProfileResultResult;
    int m_downloadToProfileResultValue2;
    unsigned m_downloadFinishedValue2;
    unsigned m_downloadFinishedValue3;
    unsigned m_downloadFinishedValue4;
    unsigned m_deviceReconnectResult;
    unsigned m_entryMeterResultResult;
    unsigned m_entryMeterResultValue2;
    unsigned m_entryMeterResultValue3;
};

class CSPHProfileManagerSA {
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
    void onEvent(unsigned id) __asm__("FUN_090f0c5c");

private:
    const CSPHProfileManagerSAAttributes *attributes() const { return m_attributes; }
    short id() __asm__("FUN_086fcf76");
    const char *name() __asm__("FUN_086fcfd8");
    int flag(int valid) __asm__("FUN_086fcffe");
    int send(CSPHProfileManagerSAEvent *event) __asm__("FUN_086fe934");

    char m_4[176];
    CSPHProfileManagerSAAttributes *m_attributes;
};

static inline CSPHProfileManagerSAEvent *createEvent(int session, const short &id, int counter)
{
    CSPHProfileManagerSAEvent *event = new CSPHProfileManagerSAEvent(42, id, 0, 0, counter, session);
    if (!event)
        hbAssertFailed(1082, sourceFile);
    return event;
}

void CSPHProfileManagerSA::onEvent(unsigned id)
{
    CHBTrace trace(&eventTrace);
    if (!m_attributes)
        hbAssertFailed(1073, sourceFile);
    CSPHProfileManagerSAEvent *event = createEvent(session(id), this->id(), nextEventCounter());
    if (id == 0x80000000) {
        trace.info(newDeviceConnectedResponse, name(), 2000);
        event->setType(4, 2000);
        event->putString(attributes()->m_newDeviceConnectedResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000007) {
        trace.info(downloadToProfileResultResponse, name(), 2001);
        event->setType(4, 2001);
        event->writeInt32(attributes()->m_downloadToProfileResultResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt32(attributes()->m_downloadToProfileResultValue2);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000009) {
        trace.info(restartDownloadResultResponse, name(), 2002);
        event->setType(4, 2002);
        event->writeInt32(attributes()->m_downloadToProfileResultResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt32(attributes()->m_downloadToProfileResultValue2);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000002) {
        trace.info(downloadFinishedResponse, name(), 2003);
        event->setType(4, 2003);
        event->writeInt32(attributes()->m_downloadToProfileResultResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt64(attributes()->m_downloadFinishedValue2);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt64(attributes()->m_downloadFinishedValue3);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt64(attributes()->m_downloadFinishedValue4);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000001) {
        trace.info(deviceReconnectResponse, name(), 2004);
        event->setType(4, 2004);
        event->writeInt64(attributes()->m_deviceReconnectResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putString(attributes()->m_newDeviceConnectedResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt32(attributes()->m_downloadToProfileResultValue2);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000003) {
        trace.info(selectActiveProfileResultResponse, name(), 2005);
        event->setType(4, 2005);
        event->writeInt32(attributes()->m_downloadToProfileResultResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000004) {
        trace.info(setPINresultResponse, name(), 2006);
        event->setType(4, 2006);
        event->writeInt32(attributes()->m_downloadToProfileResultResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000005) {
        trace.info(savePINresultResponse, name(), 2007);
        event->setType(4, 2007);
        event->writeInt32(attributes()->m_downloadToProfileResultResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000006) {
        trace.info(setProfileNameResultResponse, name(), 2008);
        event->setType(4, 2008);
        event->writeInt32(attributes()->m_downloadToProfileResultResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000008) {
        trace.info(deleteProfilesResultResponse, name(), 2009);
        event->setType(4, 2009);
        event->writeInt32(attributes()->m_downloadToProfileResultResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x8000000a) {
        trace.info(moveHomeProfileResultResponse, name(), 2010);
        event->setType(4, 2010);
        event->writeInt32(attributes()->m_downloadToProfileResultResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x8000000b) {
        trace.info(entryMeterResultResponse, name(), 2011);
        event->setType(4, 2011);
        event->writeInt64(attributes()->m_entryMeterResultResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt64(attributes()->m_entryMeterResultValue2);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt64(attributes()->m_entryMeterResultValue3);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0xc0000000) {
        event->setType(2, 1);
        int valid = attributes()->m_activeProfileValid;
        event->writeInt64(attributes()->m_activeProfile);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(activeProfileUpdate, name(), 1, flag(valid));
    } else if (id == 0xc0000001) {
        event->setType(2, 2);
        int valid = attributes()->m_homeProfileValid;
        event->writeInt64(attributes()->m_homeProfile);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(homeProfileUpdate, name(), 2, flag(valid));
    } else if (id == 0xc0000002) {
        event->setType(2, 3);
        int valid = attributes()->m_profileInfoValid;
        const ProfileInfoList &list = attributes()->m_profileInfo;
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
        trace.info(profileInfoUpdate, name(), 3, flag(valid));
    } else if (id == 0xc0000003) {
        event->setType(2, 4);
        int valid = attributes()->m_downloadCountValid;
        event->writeInt64(attributes()->m_downloadCount);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(downloadCountUpdate, name(), 4, flag(valid));
    } else if (id == 0xc0000004) {
        event->setType(2, 5);
        int valid = attributes()->m_deviceConnectedValid;
        event->writeBool(attributes()->m_deviceConnected);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(deviceConnectedUpdate, name(), 5, flag(valid));
    } else if (id == 0xc0000005) {
        event->setType(2, 6);
        int valid = attributes()->m_downloadActiveValid;
        event->writeBool(attributes()->m_downloadActive);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(downloadActiveUpdate, name(), 6, flag(valid));
    } else if (id == 0xc0000006) {
        event->setType(2, 7);
        int valid = attributes()->m_maxLocalEntriesValid;
        event->writeInt64(attributes()->m_maxLocalEntries);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(maxLocalEntriesUpdate, name(), 7, flag(valid));
    } else if (id == 0xc0000007) {
        event->setType(2, 8);
        int valid = attributes()->m_maxPhoneEntriesValid;
        event->writeInt64(attributes()->m_maxPhoneEntries);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(maxPhoneEntriesUpdate, name(), 8, flag(valid));
    } else if (id == 0xc0000008) {
        event->setType(2, 9);
        int valid = attributes()->m_maxTopDestEntriesValid;
        event->writeInt64(attributes()->m_maxTopDestEntries);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(maxTopDestEntriesUpdate, name(), 9, flag(valid));
    } else if (id == 0xc0000009) {
        event->setType(2, 10);
        int valid = attributes()->m_maxPhoneCacheSizeValid;
        event->writeInt64(attributes()->m_maxPhoneCacheSize);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(maxPhoneCacheSizeUpdate, name(), 10, flag(valid));
    } else {
        trace.error(unknownEvent, name(), id);
        goto done;
    }
    if (!event)
        hbAssertFailed(1460, sourceFile);
    if (!send(event))
        hbAssertFailed(1462, sourceFile);
    return;
fail:
    if (lockStatus(&saLock) == -1)
        hbAssertFailed(1469, sourceFile);
done:
    if (event)
        event->destroy();
}
