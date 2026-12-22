/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN21CSPHTmcOnRouteSAEventnwEj=0x0807e738 _ZN21CSPHTmcOnRouteSAEventC1Eisiiii=0x08700b78 */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");
int nextEventCounter() __asm__("FUN_08700ad0");

extern char saLock __asm__("d_09cf5e04");
extern const CHBTraceInfo eventTrace __asm__("d_09d7df20");
extern const char sourceFile[] __asm__("s_0998a850");
extern const char tmcMessageResponse[] __asm__("s_0998accc");
extern const char tmcMessagesAheadUpdate[] __asm__("s_0998ad00");
extern const char urgentMessagesUpdate[] __asm__("s_0998ad3c");
extern const char unknownEvent[] __asm__("s_0998ad74");

struct TmcMessageResult {
    int m_0[1];
};

struct TmcMessagesAheadList {
    int count() const { return m_0; }
    const TmcMessageResult &at(int index) const __asm__("FUN_0905af9c");

    int m_0;
    char m_4[192];
};

struct UrgentMessagesList {
    int count() const { return m_0; }
    const TmcMessageResult &at(int index) const __asm__("FUN_0905af9c");

    int m_0;
    char m_4[192];
};

struct CSPHTmcOnRouteSAEvent {
    CSPHTmcOnRouteSAEvent(int service, short id, int a, int b, int counter, int session);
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
    void put(const TmcMessageResult &value) __asm__("FUN_0905afd8");

    char m_4[28];
    int m_kind;
    short m_type;
    char m_38[42];
};

struct CSPHTmcOnRouteSAAttributes {
    char m_0[100];
    TmcMessagesAheadList m_tmcMessagesAhead;
    UrgentMessagesList m_urgentMessages;
    int m_tmcMessagesAheadValid;
    int m_urgentMessagesValid;
    char m_500[4];
    TmcMessageResult m_tmcMessageResult;
};

class CSPHTmcOnRouteSA {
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
    void onEvent(unsigned id) __asm__("FUN_0905d53c");

private:
    const CSPHTmcOnRouteSAAttributes *attributes() const { return m_attributes; }
    short id() __asm__("FUN_086fcf76");
    const char *name() __asm__("FUN_086fcfd8");
    int flag(int valid) __asm__("FUN_086fcffe");
    int send(CSPHTmcOnRouteSAEvent *event) __asm__("FUN_086fe934");

    char m_4[176];
    CSPHTmcOnRouteSAAttributes *m_attributes;
};

static inline CSPHTmcOnRouteSAEvent *createEvent(int session, const short &id, int counter)
{
    CSPHTmcOnRouteSAEvent *event = new CSPHTmcOnRouteSAEvent(27, id, 0, 0, counter, session);
    if (!event)
        hbAssertFailed(467, sourceFile);
    return event;
}

void CSPHTmcOnRouteSA::onEvent(unsigned id)
{
    CHBTrace trace(&eventTrace);
    if (!m_attributes)
        hbAssertFailed(458, sourceFile);
    CSPHTmcOnRouteSAEvent *event = createEvent(session(id), this->id(), nextEventCounter());
    if (id == 0x80000000) {
        trace.info(tmcMessageResponse, name(), 2000);
        event->setType(4, 2000);
        event->put(attributes()->m_tmcMessageResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0xc0000000) {
        event->setType(2, 1);
        int valid = attributes()->m_tmcMessagesAheadValid;
        const TmcMessagesAheadList &list = attributes()->m_tmcMessagesAhead;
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
        trace.info(tmcMessagesAheadUpdate, name(), 1, flag(valid));
    } else if (id == 0xc0000001) {
        event->setType(2, 2);
        int valid = attributes()->m_urgentMessagesValid;
        const UrgentMessagesList &list = attributes()->m_urgentMessages;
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
        trace.info(urgentMessagesUpdate, name(), 2, flag(valid));
    } else {
        trace.error(unknownEvent, name(), id);
        goto done;
    }
    if (!event)
        hbAssertFailed(550, sourceFile);
    if (!send(event))
        hbAssertFailed(552, sourceFile);
    return;
fail:
    if (lockStatus(&saLock) == -1)
        hbAssertFailed(559, sourceFile);
done:
    if (event)
        event->destroy();
}
