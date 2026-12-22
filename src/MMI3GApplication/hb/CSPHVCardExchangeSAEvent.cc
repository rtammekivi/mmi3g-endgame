/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN24CSPHVCardExchangeSAEventnwEj=0x0807e738 _ZN24CSPHVCardExchangeSAEventC1Eisiiii=0x08700b78 */
#include "CHBString.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");
int nextEventCounter() __asm__("FUN_08700ad0");

extern char saLock __asm__("d_09cf5e04");
extern const CHBTraceInfo eventTrace __asm__("d_09d800c0");
extern const char sourceFile[] __asm__("s_099cfa14");
extern const char viewResponse[] __asm__("s_099d059c");
extern const char invalidDataResponse[] __asm__("s_099d05d0");
extern const char spellerResponse[] __asm__("s_099d0608");
extern const char importVCardResponse[] __asm__("s_099d0640");
extern const char exportVCardResponse[] __asm__("s_099d067c");
extern const char setSortOrderResponse[] __asm__("s_099d06b8");
extern const char sdCardLeftInsertedUpdate[] __asm__("s_099d06f4");
extern const char sdCardRightInsertedUpdate[] __asm__("s_099d0730");
extern const char usbStickInsertedUpdate[] __asm__("s_099d0770");
extern const char scanProgressUpdate[] __asm__("s_099d07ac");
extern const char importProgressUpdate[] __asm__("s_099d07e4");
extern const char objectPushInProgressUpdate[] __asm__("s_099d081c");
extern const char exportProgressUpdate[] __asm__("s_099d085c");
extern const char viewSizeUpdate[] __asm__("s_099d0894");
extern const char unknownEvent[] __asm__("s_099d08c8");

struct ViewValue2Item;

struct ViewValue2List {
    int count() const { return m_0; }
    const ViewValue2Item &at(int index) const __asm__("FUN_0883bbec");

    int m_0;
    char m_4[44];
};

struct CSPHVCardExchangeSAEvent {
    CSPHVCardExchangeSAEvent(int service, short id, int a, int b, int counter, int session);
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
    void put(const ViewValue2Item &value) __asm__("FUN_0908c1e8");
    void putInt64(long long value) __asm__("FUN_09052abc");
    template <class T> void writeInt64(const T &value) { putInt64(value); }
    void putString(const CHBString &value) __asm__("FUN_08700aa8");
    void putBool(int value) __asm__("FUN_09052b14");
    template <class T> void writeBool(const T &value) { putBool(value); }

    char m_4[28];
    int m_kind;
    short m_type;
    char m_38[42];
};

struct CSPHVCardExchangeSAAttributes {
    char m_0[100];
    int m_sdCardLeftInserted;
    int m_sdCardRightInserted;
    int m_usbStickInserted;
    unsigned m_scanProgress;
    unsigned m_importProgress;
    int m_objectPushInProgress;
    unsigned m_exportProgress;
    int m_viewSize;
    int m_sdCardLeftInsertedValid;
    int m_sdCardRightInsertedValid;
    int m_usbStickInsertedValid;
    int m_scanProgressValid;
    int m_importProgressValid;
    int m_objectPushInProgressValid;
    int m_exportProgressValid;
    int m_viewSizeValid;
    char m_164[40];
    int m_viewResult;
    ViewValue2List m_viewValue2;
    int m_invalidDataResult;
    unsigned m_spellerValue1;
    CHBString m_spellerValue2;
    CHBString m_spellerValue3;
    int m_spellerValue4;
    unsigned m_importVCardValue1;
    unsigned m_importVCardValue2;
    int m_importVCardValue3;
};

class CSPHVCardExchangeSA {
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
    void onEvent(unsigned id) __asm__("FUN_0911ea1c");

private:
    const CSPHVCardExchangeSAAttributes *attributes() const { return m_attributes; }
    short id() __asm__("FUN_086fcf76");
    const char *name() __asm__("FUN_086fcfd8");
    int flag(int valid) __asm__("FUN_086fcffe");
    int send(CSPHVCardExchangeSAEvent *event) __asm__("FUN_086fe934");

    char m_4[176];
    CSPHVCardExchangeSAAttributes *m_attributes;
};

static inline CSPHVCardExchangeSAEvent *createEvent(int session, const short &id, int counter)
{
    CSPHVCardExchangeSAEvent *event = new CSPHVCardExchangeSAEvent(54, id, 0, 0, counter, session);
    if (!event)
        hbAssertFailed(871, sourceFile);
    return event;
}

void CSPHVCardExchangeSA::onEvent(unsigned id)
{
    CHBTrace trace(&eventTrace);
    if (!m_attributes)
        hbAssertFailed(862, sourceFile);
    CSPHVCardExchangeSAEvent *event = createEvent(session(id), this->id(), nextEventCounter());
    if (id == 0x80000001) {
        trace.info(viewResponse, name(), 2000);
        event->setType(4, 2000);
        event->writeInt32(attributes()->m_viewResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        const ViewValue2List &list = attributes()->m_viewValue2;
        int count = list.count();
        event->writeInt32(count);
        if (lockStatus(&saLock) != -1)
            goto fail;
        for (int i = 0; i < count; ++i) {
            event->put(list.at(i));
            if (lockStatus(&saLock) != -1)
                goto fail;
        }
    } else if (id == 0x80000002) {
        trace.info(invalidDataResponse, name(), 2001);
        event->setType(4, 2001);
        event->writeInt32(attributes()->m_invalidDataResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000000) {
        trace.info(spellerResponse, name(), 2002);
        event->setType(4, 2002);
        event->writeInt32(attributes()->m_viewResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        {
            const ViewValue2List &list = attributes()->m_viewValue2;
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
        event->writeInt64(attributes()->m_spellerValue1);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putString(attributes()->m_spellerValue2);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putString(attributes()->m_spellerValue3);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeBool(attributes()->m_spellerValue4);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000003) {
        trace.info(importVCardResponse, name(), 2003);
        event->setType(4, 2003);
        event->writeInt32(attributes()->m_viewResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt64(attributes()->m_importVCardValue1);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt64(attributes()->m_importVCardValue2);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt32(attributes()->m_importVCardValue3);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000004) {
        trace.info(exportVCardResponse, name(), 2004);
        event->setType(4, 2004);
        event->writeInt32(attributes()->m_viewResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt64(attributes()->m_importVCardValue1);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt64(attributes()->m_importVCardValue2);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt32(attributes()->m_importVCardValue3);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000005) {
        trace.info(setSortOrderResponse, name(), 2005);
        event->setType(4, 2005);
        event->writeInt32(attributes()->m_viewResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0xc0000000) {
        event->setType(2, 1);
        int valid = attributes()->m_sdCardLeftInsertedValid;
        event->writeInt32(attributes()->m_sdCardLeftInserted);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(sdCardLeftInsertedUpdate, name(), 1, flag(valid));
    } else if (id == 0xc0000001) {
        event->setType(2, 2);
        int valid = attributes()->m_sdCardRightInsertedValid;
        event->writeInt32(attributes()->m_sdCardRightInserted);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(sdCardRightInsertedUpdate, name(), 2, flag(valid));
    } else if (id == 0xc0000002) {
        event->setType(2, 3);
        int valid = attributes()->m_usbStickInsertedValid;
        event->writeInt32(attributes()->m_usbStickInserted);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(usbStickInsertedUpdate, name(), 3, flag(valid));
    } else if (id == 0xc0000003) {
        event->setType(2, 4);
        int valid = attributes()->m_scanProgressValid;
        event->writeInt64(attributes()->m_scanProgress);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(scanProgressUpdate, name(), 4, flag(valid));
    } else if (id == 0xc0000004) {
        event->setType(2, 5);
        int valid = attributes()->m_importProgressValid;
        event->writeInt64(attributes()->m_importProgress);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(importProgressUpdate, name(), 5, flag(valid));
    } else if (id == 0xc0000005) {
        event->setType(2, 6);
        int valid = attributes()->m_objectPushInProgressValid;
        event->writeBool(attributes()->m_objectPushInProgress);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(objectPushInProgressUpdate, name(), 6, flag(valid));
    } else if (id == 0xc0000006) {
        event->setType(2, 7);
        int valid = attributes()->m_exportProgressValid;
        event->writeInt64(attributes()->m_exportProgress);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(exportProgressUpdate, name(), 7, flag(valid));
    } else if (id == 0xc0000007) {
        event->setType(2, 8);
        int valid = attributes()->m_viewSizeValid;
        event->writeInt32(attributes()->m_viewSize);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(viewSizeUpdate, name(), 8, flag(valid));
    } else {
        trace.error(unknownEvent, name(), id);
        goto done;
    }
    if (!event)
        hbAssertFailed(1170, sourceFile);
    if (!send(event))
        hbAssertFailed(1172, sourceFile);
    return;
fail:
    if (lockStatus(&saLock) == -1)
        hbAssertFailed(1179, sourceFile);
done:
    if (event)
        event->destroy();
}
