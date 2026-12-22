/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN25CSPHSwdlDeviceInfoSAEventnwEj=0x0807e738 _ZN25CSPHSwdlDeviceInfoSAEventC1Eisiiii=0x08700b78 */
#include "CHBString.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");
int nextEventCounter() __asm__("FUN_08700ad0");

extern char saLock __asm__("d_09cf5e04");
extern const CHBTraceInfo eventTrace __asm__("d_09d7fb20");
extern const char sourceFile[] __asm__("s_099c3844");
extern const char getDevicesResponse[] __asm__("s_099c4668");
extern const char getModulesResponse[] __asm__("s_099c469c");
extern const char getLanguagesResponse[] __asm__("s_099c46d0");
extern const char getErrorsResponse[] __asm__("s_099c4708");
extern const char isDataModuleResponse[] __asm__("s_099c473c");
extern const char isNoExclusiveBoloUpdateResponse[] __asm__("s_099c4774");
extern const char getVersionsResponse[] __asm__("s_099c47b8");
extern const char getTargetVersionsResponse[] __asm__("s_099c47f0");
extern const char getAdditionalInfoResponse[] __asm__("s_099c482c");
extern const char getFileNamesResponse[] __asm__("s_099c4868");
extern const char getFileDetailsResponse[] __asm__("s_099c48a0");
extern const char getInfoFilePathResponse[] __asm__("s_099c48d8");
extern const char summaryChangedUpdate[] __asm__("s_099c4914");
extern const char unknownEvent[] __asm__("s_099c494c");

struct GetDevicesResultList {
    int count() const { return m_0; }
    const CHBString &at(int index) const __asm__("FUN_0806c590");

    int m_0;
    char m_4[12];
};

struct GetDevicesValue2List {
    int count() const { return m_0; }
    const int &at(int index) const __asm__("FUN_080a0610");

    int m_0;
    char m_4[12];
};

struct GetModulesResultList {
    int count() const { return m_0; }
    const CHBString &at(int index) const __asm__("FUN_0806c590");

    int m_0;
    char m_4[12];
};

struct GetModulesValue3List {
    int count() const { return m_0; }
    const unsigned char &at(int index) const __asm__("FUN_08085ec0");

    int m_0;
    char m_4[12];
};

struct GetLanguagesResultList {
    int count() const { return m_0; }
    const CHBString &at(int index) const __asm__("FUN_0806c590");

    int m_0;
    char m_4[12];
};

struct GetErrorsResultList {
    int count() const { return m_0; }
    const int &at(int index) const __asm__("FUN_080a0610");

    int m_0;
    char m_4[12];
};

struct GetErrorsValue2List {
    int count() const { return m_0; }
    const unsigned char &at(int index) const __asm__("FUN_08085ec0");

    int m_0;
    char m_4[12];
};

struct GetVersionsResultList {
    int count() const { return m_0; }
    const unsigned &at(int index) const __asm__("FUN_080d3950");

    int m_0;
    char m_4[12];
};

struct GetFileNamesResultList {
    int count() const { return m_0; }
    const CHBString &at(int index) const __asm__("FUN_0806c590");

    int m_0;
    char m_4[12];
};

struct CSPHSwdlDeviceInfoSAEvent {
    CSPHSwdlDeviceInfoSAEvent(int service, short id, int a, int b, int counter, int session);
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
    void putInt16(short value) __asm__("FUN_08703dcc");
    void writeInt16(const short &value) { putInt16(value); }
    void putBool(int value) __asm__("FUN_09052b14");
    template <class T> void writeBool(const T &value) { putBool(value); }
    void putInt64(long long value) __asm__("FUN_09052abc");
    template <class T> void writeInt64(const T &value) { putInt64(value); }

    char m_4[28];
    int m_kind;
    short m_type;
    char m_38[42];
};

struct CSPHSwdlDeviceInfoSAAttributes {
    char m_0[100];
    CHBString m_summaryChanged;
    int m_summaryChangedValid;
    char m_108[92];
    GetDevicesResultList m_getDevicesResult;
    GetDevicesValue2List m_getDevicesValue2;
    GetModulesResultList m_getModulesResult;
    GetModulesValue3List m_getModulesValue3;
    GetLanguagesResultList m_getLanguagesResult;
    unsigned char m_getLanguagesValue2;
    unsigned char m_getLanguagesValue3;
    char m_282[2];
    GetErrorsResultList m_getErrorsResult;
    GetErrorsValue2List m_getErrorsValue2;
    int m_isDataModuleResult;
    int m_isNoExclusiveBoloUpdateResult;
    GetVersionsResultList m_getVersionsResult;
    GetFileNamesResultList m_getFileNamesResult;
    int m_getFileDetailsResult;
    unsigned m_getFileDetailsValue2;
    unsigned m_getFileDetailsValue3;
    unsigned m_getFileDetailsValue4;
    int m_getFileDetailsValue5;
    int m_getFileDetailsValue6;
    CHBString m_getFileDetailsValue7;
    CHBString m_getFileDetailsValue8;
    CHBString m_getInfoFilePathResult;
    CHBString m_getInfoFilePathValue2;
};

class CSPHSwdlDeviceInfoSA {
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
    void onEvent(unsigned id) __asm__("FUN_09102994");

private:
    const CSPHSwdlDeviceInfoSAAttributes *attributes() const { return m_attributes; }
    short id() __asm__("FUN_086fcf76");
    const char *name() __asm__("FUN_086fcfd8");
    int flag(int valid) __asm__("FUN_086fcffe");
    int send(CSPHSwdlDeviceInfoSAEvent *event) __asm__("FUN_086fe934");

    char m_4[176];
    CSPHSwdlDeviceInfoSAAttributes *m_attributes;
};

static inline CSPHSwdlDeviceInfoSAEvent *createEvent(int session, const short &id, int counter)
{
    CSPHSwdlDeviceInfoSAEvent *event = new CSPHSwdlDeviceInfoSAEvent(46, id, 0, 0, counter, session);
    if (!event)
        hbAssertFailed(853, sourceFile);
    return event;
}

void CSPHSwdlDeviceInfoSA::onEvent(unsigned id)
{
    CHBTrace trace(&eventTrace);
    if (!m_attributes)
        hbAssertFailed(844, sourceFile);
    CSPHSwdlDeviceInfoSAEvent *event = createEvent(session(id), this->id(), nextEventCounter());
    if (id == 0x80000000) {
        trace.info(getDevicesResponse, name(), 2000);
        event->setType(4, 2000);
        {
            const GetDevicesResultList &list = attributes()->m_getDevicesResult;
            int count = list.count();
            event->writeInt32(count);
            if (lockStatus(&saLock) != -1)
                goto fail;
            for (int i = 0; i < count; ++i) {
                event->putString(list.at(i));
                if (lockStatus(&saLock) != -1)
                    goto fail;
            }
        }
        {
            const GetDevicesValue2List &list = attributes()->m_getDevicesValue2;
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
    } else if (id == 0x80000001) {
        trace.info(getModulesResponse, name(), 2001);
        event->setType(4, 2001);
        {
            const GetModulesResultList &list = attributes()->m_getModulesResult;
            int count = list.count();
            event->writeInt32(count);
            if (lockStatus(&saLock) != -1)
                goto fail;
            for (int i = 0; i < count; ++i) {
                event->putString(list.at(i));
                if (lockStatus(&saLock) != -1)
                    goto fail;
            }
        }
        {
            const GetDevicesValue2List &list = attributes()->m_getDevicesValue2;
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
        {
            const GetModulesValue3List &list = attributes()->m_getModulesValue3;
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
    } else if (id == 0x80000002) {
        trace.info(getLanguagesResponse, name(), 2002);
        event->setType(4, 2002);
        {
            const GetLanguagesResultList &list = attributes()->m_getLanguagesResult;
            int count = list.count();
            event->writeInt32(count);
            if (lockStatus(&saLock) != -1)
                goto fail;
            for (int i = 0; i < count; ++i) {
                event->putString(list.at(i));
                if (lockStatus(&saLock) != -1)
                    goto fail;
            }
        }
        event->writeInt16(attributes()->m_getLanguagesValue2);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt16(attributes()->m_getLanguagesValue3);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x8000000a) {
        trace.info(getErrorsResponse, name(), 2003);
        event->setType(4, 2003);
        {
            const GetErrorsResultList &list = attributes()->m_getErrorsResult;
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
        {
            const GetErrorsValue2List &list = attributes()->m_getErrorsValue2;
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
    } else if (id == 0x80000003) {
        trace.info(isDataModuleResponse, name(), 2004);
        event->setType(4, 2004);
        event->writeBool(attributes()->m_isDataModuleResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000004) {
        trace.info(isNoExclusiveBoloUpdateResponse, name(), 2005);
        event->setType(4, 2005);
        event->writeBool(attributes()->m_isNoExclusiveBoloUpdateResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000005) {
        trace.info(getVersionsResponse, name(), 2006);
        event->setType(4, 2006);
        const GetVersionsResultList &list = attributes()->m_getVersionsResult;
        int count = list.count();
        event->writeInt32(count);
        if (lockStatus(&saLock) != -1)
            goto fail;
        for (int i = 0; i < count; ++i) {
            event->writeInt64(list.at(i));
            if (lockStatus(&saLock) != -1)
                goto fail;
        }
    } else if (id == 0x80000006) {
        trace.info(getTargetVersionsResponse, name(), 2007);
        event->setType(4, 2007);
        const GetVersionsResultList &list = attributes()->m_getVersionsResult;
        int count = list.count();
        event->writeInt32(count);
        if (lockStatus(&saLock) != -1)
            goto fail;
        for (int i = 0; i < count; ++i) {
            event->writeInt64(list.at(i));
            if (lockStatus(&saLock) != -1)
                goto fail;
        }
    } else if (id == 0x80000007) {
        trace.info(getAdditionalInfoResponse, name(), 2008);
        event->setType(4, 2008);
        const GetDevicesValue2List &list = attributes()->m_getDevicesValue2;
        int count = list.count();
        event->writeInt32(count);
        if (lockStatus(&saLock) != -1)
            goto fail;
        for (int i = 0; i < count; ++i) {
            event->putInt32(list.at(i));
            if (lockStatus(&saLock) != -1)
                goto fail;
        }
    } else if (id == 0x80000008) {
        trace.info(getFileNamesResponse, name(), 2009);
        event->setType(4, 2009);
        const GetFileNamesResultList &list = attributes()->m_getFileNamesResult;
        int count = list.count();
        event->writeInt32(count);
        if (lockStatus(&saLock) != -1)
            goto fail;
        for (int i = 0; i < count; ++i) {
            event->putString(list.at(i));
            if (lockStatus(&saLock) != -1)
                goto fail;
        }
    } else if (id == 0x80000009) {
        trace.info(getFileDetailsResponse, name(), 2010);
        event->setType(4, 2010);
        event->writeInt32(attributes()->m_getFileDetailsResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt64(attributes()->m_getFileDetailsValue2);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt64(attributes()->m_getFileDetailsValue3);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt64(attributes()->m_getFileDetailsValue4);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeBool(attributes()->m_getFileDetailsValue5);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeBool(attributes()->m_getFileDetailsValue6);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putString(attributes()->m_getFileDetailsValue7);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putString(attributes()->m_getFileDetailsValue8);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x8000000b) {
        trace.info(getInfoFilePathResponse, name(), 2011);
        event->setType(4, 2011);
        event->putString(attributes()->m_getInfoFilePathResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putString(attributes()->m_getInfoFilePathValue2);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0xc0000000) {
        event->setType(2, 1);
        int valid = attributes()->m_summaryChangedValid;
        event->putString(attributes()->m_summaryChanged);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(summaryChangedUpdate, name(), 1, flag(valid));
    } else {
        trace.error(unknownEvent, name(), id);
        goto done;
    }
    if (!event)
        hbAssertFailed(1222, sourceFile);
    if (!send(event))
        hbAssertFailed(1224, sourceFile);
    return;
fail:
    if (lockStatus(&saLock) == -1)
        hbAssertFailed(1231, sourceFile);
done:
    if (event)
        event->destroy();
}
