/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN22CSPHSwdlLoggingSAEventnwEj=0x0807e738 _ZN22CSPHSwdlLoggingSAEventC1Eisiiii=0x08700b78 */
#include "CHBString.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");
int nextEventCounter() __asm__("FUN_08700ad0");

extern char saLock __asm__("d_09cf5e04");
extern const CHBTraceInfo eventTrace __asm__("d_09d7fbc0");
extern const char sourceFile[] __asm__("s_099c4dd0");
extern const char getHistoryResponse[] __asm__("s_099c5570");
extern const char setUpdateResponse[] __asm__("s_099c55a4");
extern const char getGeneralInformationResponse[] __asm__("s_099c55d8");
extern const char getUnusualEventsResponse[] __asm__("s_099c5618");
extern const char getUnusualEventResponse[] __asm__("s_099c5654");
extern const char unknownEvent[] __asm__("s_099c5690");

struct GetHistoryResultList {
    int count() const { return m_0; }
    const CHBString &at(int index) const __asm__("FUN_0806c590");

    int m_0;
    char m_4[12];
};

struct GetHistoryValue2List {
    int count() const { return m_0; }
    const int &at(int index) const __asm__("FUN_080a0610");

    int m_0;
    char m_4[12];
};

struct GetGeneralInformationValue7List {
    int count() const { return m_0; }
    const int &at(int index) const __asm__("FUN_080a0610");

    int m_0;
    char m_4[12];
};

struct GetGeneralInformationValue10List {
    int count() const { return m_0; }
    const int &at(int index) const __asm__("FUN_080a0610");

    int m_0;
    char m_4[12];
};

struct GetUnusualEventsResultList {
    int count() const { return m_0; }
    const int &at(int index) const __asm__("FUN_080a0610");

    int m_0;
    char m_4[12];
};

struct GetUnusualEventsValue2List {
    int count() const { return m_0; }
    const CHBString &at(int index) const __asm__("FUN_0806c590");

    int m_0;
    char m_4[12];
};

struct CSPHSwdlLoggingSAEvent {
    CSPHSwdlLoggingSAEvent(int service, short id, int a, int b, int counter, int session);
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
    void putBool(int value) __asm__("FUN_09052b14");
    template <class T> void writeBool(const T &value) { putBool(value); }
    void putByte(char value) __asm__("FUN_090c11b8");
    template <class T> void writeByte(const T &value) { putByte(value); }

    char m_4[28];
    int m_kind;
    short m_type;
    char m_38[42];
};

struct CSPHSwdlLoggingSAAttributes {
    char m_0[184];
    GetHistoryResultList m_getHistoryResult;
    GetHistoryValue2List m_getHistoryValue2;
    unsigned short m_setUpdateResult;
    char m_218[2];
    int m_getGeneralInformationResult;
    CHBString m_getGeneralInformationValue2;
    CHBString m_getGeneralInformationValue3;
    int m_getGeneralInformationValue4;
    CHBString m_getGeneralInformationValue5;
    int m_getGeneralInformationValue6;
    GetGeneralInformationValue7List m_getGeneralInformationValue7;
    int m_getGeneralInformationValue8;
    unsigned short m_getGeneralInformationValue9;
    char m_266[2];
    GetGeneralInformationValue10List m_getGeneralInformationValue10;
    GetUnusualEventsResultList m_getUnusualEventsResult;
    GetUnusualEventsValue2List m_getUnusualEventsValue2;
    int m_getUnusualEventResult;
    CHBString m_getUnusualEventValue2;
    CHBString m_getUnusualEventValue3;
    CHBString m_getUnusualEventValue4;
    char m_getUnusualEventValue5;
    char m_333[3];
    int m_getUnusualEventValue6;
};

class CSPHSwdlLoggingSA {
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
    void onEvent(unsigned id) __asm__("FUN_09104b08");

private:
    const CSPHSwdlLoggingSAAttributes *attributes() const { return m_attributes; }
    short id() __asm__("FUN_086fcf76");
    const char *name() __asm__("FUN_086fcfd8");
    int flag(int valid) __asm__("FUN_086fcffe");
    int send(CSPHSwdlLoggingSAEvent *event) __asm__("FUN_086fe934");

    char m_4[176];
    CSPHSwdlLoggingSAAttributes *m_attributes;
};

static inline CSPHSwdlLoggingSAEvent *createEvent(int session, const short &id, int counter)
{
    CSPHSwdlLoggingSAEvent *event = new CSPHSwdlLoggingSAEvent(47, id, 0, 0, counter, session);
    if (!event)
        hbAssertFailed(579, sourceFile);
    return event;
}

void CSPHSwdlLoggingSA::onEvent(unsigned id)
{
    CHBTrace trace(&eventTrace);
    if (!m_attributes)
        hbAssertFailed(570, sourceFile);
    CSPHSwdlLoggingSAEvent *event = createEvent(session(id), this->id(), nextEventCounter());
    if (id == 0x80000000) {
        trace.info(getHistoryResponse, name(), 2000);
        event->setType(4, 2000);
        {
            const GetHistoryResultList &list = attributes()->m_getHistoryResult;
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
            const GetHistoryValue2List &list = attributes()->m_getHistoryValue2;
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
        trace.info(setUpdateResponse, name(), 2001);
        event->setType(4, 2001);
        event->writeInt32(attributes()->m_setUpdateResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000002) {
        trace.info(getGeneralInformationResponse, name(), 2002);
        event->setType(4, 2002);
        event->writeBool(attributes()->m_getGeneralInformationResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putString(attributes()->m_getGeneralInformationValue2);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putString(attributes()->m_getGeneralInformationValue3);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeBool(attributes()->m_getGeneralInformationValue4);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putString(attributes()->m_getGeneralInformationValue5);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt32(attributes()->m_getGeneralInformationValue6);
        if (lockStatus(&saLock) != -1)
            goto fail;
        {
            const GetGeneralInformationValue7List &list = attributes()->m_getGeneralInformationValue7;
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
        event->writeBool(attributes()->m_getGeneralInformationValue8);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt32(attributes()->m_getGeneralInformationValue9);
        if (lockStatus(&saLock) != -1)
            goto fail;
        {
            const GetGeneralInformationValue10List &list = attributes()->m_getGeneralInformationValue10;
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
    } else if (id == 0x80000003) {
        trace.info(getUnusualEventsResponse, name(), 2003);
        event->setType(4, 2003);
        {
            const GetUnusualEventsResultList &list = attributes()->m_getUnusualEventsResult;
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
            const GetUnusualEventsValue2List &list = attributes()->m_getUnusualEventsValue2;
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
    } else if (id == 0x80000004) {
        trace.info(getUnusualEventResponse, name(), 2004);
        event->setType(4, 2004);
        event->writeInt32(attributes()->m_getUnusualEventResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putString(attributes()->m_getUnusualEventValue2);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putString(attributes()->m_getUnusualEventValue3);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putString(attributes()->m_getUnusualEventValue4);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeByte(attributes()->m_getUnusualEventValue5);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt32(attributes()->m_getUnusualEventValue6);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else {
        trace.error(unknownEvent, name(), id);
        goto done;
    }
    if (!event)
        hbAssertFailed(796, sourceFile);
    if (!send(event))
        hbAssertFailed(798, sourceFile);
    return;
fail:
    if (lockStatus(&saLock) == -1)
        hbAssertFailed(805, sourceFile);
done:
    if (event)
        event->destroy();
}
