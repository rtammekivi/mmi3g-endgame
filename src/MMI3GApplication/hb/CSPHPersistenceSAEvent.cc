/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN22CSPHPersistenceSAEventnwEj=0x0807e738 _ZN22CSPHPersistenceSAEventC1Eisiiii=0x08700b78 */
#include "CHBString.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");
int nextEventCounter() __asm__("FUN_08700ad0");

extern char saLock __asm__("d_09cf5e04");
extern const CHBTraceInfo eventTrace __asm__("d_09d7f620");
extern const char sourceFile[] __asm__("s_099b9dd0");
extern const char writeIntResponse[] __asm__("s_099bacb0");
extern const char readIntResponse[] __asm__("s_099bace4");
extern const char writeBufferResponse[] __asm__("s_099bad18");
extern const char readBufferResponse[] __asm__("s_099bad50");
extern const char writeStringResponse[] __asm__("s_099bad84");
extern const char readStringResponse[] __asm__("s_099badbc");
extern const char writeArrayResponse[] __asm__("s_099badf0");
extern const char readArrayResponse[] __asm__("s_099bae24");
extern const char writeIntSetResponse[] __asm__("s_099bae58");
extern const char readIntSetResponse[] __asm__("s_099bae90");
extern const char writeStringSetResponse[] __asm__("s_099baec4");
extern const char readStringSetResponse[] __asm__("s_099baefc");
extern const char getVisibleSystemLanguagesResponse[] __asm__("s_099baf34");
extern const char flushSQLDatabaseResponse[] __asm__("s_099baf78");
extern const char activeSQLDatabaseMediumUpdate[] __asm__("s_099bafb4");
extern const char unknownEvent[] __asm__("s_099baff8");

struct ReadBufferValue1List {
    int count() const { return m_0; }
    const char &at(int index) const __asm__("FUN_0832be04");

    int m_0;
    char m_4[12];
};

struct ReadArrayValue1List {
    int count() const { return m_0; }
    const int &at(int index) const __asm__("FUN_080a0610");

    int m_0;
    char m_4[12];
};

struct ReadStringSetValue1List {
    int count() const { return m_0; }
    const CHBString &at(int index) const __asm__("FUN_0806c590");

    int m_0;
    char m_4[12];
};

struct CSPHPersistenceSAEvent {
    CSPHPersistenceSAEvent(int service, short id, int a, int b, int counter, int session);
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
    void putInt64(long long value) __asm__("FUN_09052abc");
    template <class T> void writeInt64(const T &value) { putInt64(value); }
    void putByte(char value) __asm__("FUN_090c11b8");
    void putString(const CHBString &value) __asm__("FUN_08700aa8");

    char m_4[28];
    int m_kind;
    short m_type;
    char m_38[42];
};

struct CSPHPersistenceSAAttributes {
    char m_0[100];
    int m_activeSQLDatabaseMedium;
    int m_activeSQLDatabaseMediumValid;
    char m_108[40];
    int m_writeIntResult;
    long long m_writeIntValue2;
    int m_writeIntValue3;
    int m_readIntValue1;
    ReadBufferValue1List m_readBufferValue1;
    CHBString m_readStringValue1;
    ReadArrayValue1List m_readArrayValue1;
    ReadArrayValue1List m_readIntSetValue1;
    ReadStringSetValue1List m_readStringSetValue1;
    CHBString m_getVisibleSystemLanguagesResult;
};

class CSPHPersistenceSA {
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
    void onEvent(unsigned id) __asm__("FUN_090ebed8");

private:
    const CSPHPersistenceSAAttributes *attributes() const { return m_attributes; }
    short id() __asm__("FUN_086fcf76");
    const char *name() __asm__("FUN_086fcfd8");
    int flag(int valid) __asm__("FUN_086fcffe");
    int send(CSPHPersistenceSAEvent *event) __asm__("FUN_086fe934");

    char m_4[176];
    CSPHPersistenceSAAttributes *m_attributes;
};

static inline CSPHPersistenceSAEvent *createEvent(int session, const short &id, int counter)
{
    CSPHPersistenceSAEvent *event = new CSPHPersistenceSAEvent(12, id, 0, 0, counter, session);
    if (!event)
        hbAssertFailed(1080, sourceFile);
    return event;
}

void CSPHPersistenceSA::onEvent(unsigned id)
{
    CHBTrace trace(&eventTrace);
    if (!m_attributes)
        hbAssertFailed(1071, sourceFile);
    CSPHPersistenceSAEvent *event = createEvent(session(id), this->id(), nextEventCounter());
    if (id == 0x80000000) {
        trace.info(writeIntResponse, name(), 2000);
        event->setType(4, 2000);
        event->writeInt32(attributes()->m_writeIntResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt64(attributes()->m_writeIntValue2);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt32(attributes()->m_writeIntValue3);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000001) {
        trace.info(readIntResponse, name(), 2001);
        event->setType(4, 2001);
        event->writeInt32(attributes()->m_writeIntResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt64(attributes()->m_writeIntValue2);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt32(attributes()->m_readIntValue1);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt32(attributes()->m_writeIntValue3);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000002) {
        trace.info(writeBufferResponse, name(), 2002);
        event->setType(4, 2002);
        event->writeInt32(attributes()->m_writeIntResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt64(attributes()->m_writeIntValue2);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt32(attributes()->m_writeIntValue3);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000003) {
        trace.info(readBufferResponse, name(), 2003);
        event->setType(4, 2003);
        event->writeInt32(attributes()->m_writeIntResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt64(attributes()->m_writeIntValue2);
        if (lockStatus(&saLock) != -1)
            goto fail;
        {
            const ReadBufferValue1List &list = attributes()->m_readBufferValue1;
            int count = list.count();
            event->writeInt32(count);
            if (lockStatus(&saLock) != -1)
                goto fail;
            for (int i = 0; i < count; ++i) {
                event->putByte(list.at(i));
                if (lockStatus(&saLock) != -1)
                    goto fail;
            }
        }
        event->writeInt32(attributes()->m_writeIntValue3);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000004) {
        trace.info(writeStringResponse, name(), 2004);
        event->setType(4, 2004);
        event->writeInt32(attributes()->m_writeIntResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt64(attributes()->m_writeIntValue2);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt32(attributes()->m_writeIntValue3);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000005) {
        trace.info(readStringResponse, name(), 2005);
        event->setType(4, 2005);
        event->writeInt32(attributes()->m_writeIntResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt64(attributes()->m_writeIntValue2);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putString(attributes()->m_readStringValue1);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt32(attributes()->m_writeIntValue3);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000006) {
        trace.info(writeArrayResponse, name(), 2006);
        event->setType(4, 2006);
        event->writeInt32(attributes()->m_writeIntResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt64(attributes()->m_writeIntValue2);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt32(attributes()->m_writeIntValue3);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000007) {
        trace.info(readArrayResponse, name(), 2007);
        event->setType(4, 2007);
        event->writeInt32(attributes()->m_writeIntResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt64(attributes()->m_writeIntValue2);
        if (lockStatus(&saLock) != -1)
            goto fail;
        {
            const ReadArrayValue1List &list = attributes()->m_readArrayValue1;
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
        event->writeInt32(attributes()->m_writeIntValue3);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000008) {
        trace.info(writeIntSetResponse, name(), 2008);
        event->setType(4, 2008);
        event->writeInt32(attributes()->m_writeIntResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt64(attributes()->m_writeIntValue2);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt32(attributes()->m_writeIntValue3);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000009) {
        trace.info(readIntSetResponse, name(), 2009);
        event->setType(4, 2009);
        event->writeInt32(attributes()->m_writeIntResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt64(attributes()->m_writeIntValue2);
        if (lockStatus(&saLock) != -1)
            goto fail;
        {
            const ReadArrayValue1List &list = attributes()->m_readIntSetValue1;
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
        event->writeInt32(attributes()->m_writeIntValue3);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x8000000a) {
        trace.info(writeStringSetResponse, name(), 2010);
        event->setType(4, 2010);
        event->writeInt32(attributes()->m_writeIntResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt64(attributes()->m_writeIntValue2);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt32(attributes()->m_writeIntValue3);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x8000000b) {
        trace.info(readStringSetResponse, name(), 2011);
        event->setType(4, 2011);
        event->writeInt32(attributes()->m_writeIntResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt64(attributes()->m_writeIntValue2);
        if (lockStatus(&saLock) != -1)
            goto fail;
        {
            const ReadStringSetValue1List &list = attributes()->m_readStringSetValue1;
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
        event->writeInt32(attributes()->m_writeIntValue3);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x8000000c) {
        trace.info(getVisibleSystemLanguagesResponse, name(), 2012);
        event->setType(4, 2012);
        event->putString(attributes()->m_getVisibleSystemLanguagesResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x8000000d) {
        trace.info(flushSQLDatabaseResponse, name(), 2013);
        event->setType(4, 2013);
        event->writeInt32(attributes()->m_writeIntValue3);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0xc0000000) {
        event->setType(2, 1);
        int valid = attributes()->m_activeSQLDatabaseMediumValid;
        event->writeInt32(attributes()->m_activeSQLDatabaseMedium);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(activeSQLDatabaseMediumUpdate, name(), 1, flag(valid));
    } else {
        trace.error(unknownEvent, name(), id);
        goto done;
    }
    if (!event)
        hbAssertFailed(1473, sourceFile);
    if (!send(event))
        hbAssertFailed(1475, sourceFile);
    return;
fail:
    if (lockStatus(&saLock) == -1)
        hbAssertFailed(1482, sourceFile);
done:
    if (event)
        event->destroy();
}
