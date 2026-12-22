/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN19CSPHTIMTunerSAEventnwEj=0x0807e738 _ZN19CSPHTIMTunerSAEventC1Eisiiii=0x08700b78 */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");
int nextEventCounter() __asm__("FUN_08700ad0");

extern char saLock __asm__("d_09cf5e04");
extern const CHBTraceInfo eventTrace __asm__("d_09d7fe40");
extern const char sourceFile[] __asm__("s_099cb4cc");
extern const char playbackResponse[] __asm__("s_099cbae8");
extern const char tIMMessageListUpdate[] __asm__("s_099cbb1c");
extern const char tIMTimerListUpdate[] __asm__("s_099cbb54");
extern const char tIMStatusUpdate[] __asm__("s_099cbb8c");
extern const char tIMMemoUsageUpdate[] __asm__("s_099cbbc0");
extern const char tIMAvailableUpdate[] __asm__("s_099cbbf8");
extern const char tIMRecordingSettingsUpdate[] __asm__("s_099cbc30");
extern const char unknownEvent[] __asm__("s_099cbc70");

struct TIMStatus {
    int m_0[2];
};

struct TIMMemoUsage {
    int m_0[1];
};

struct TIMRecordingSettings {
    int m_0[2];
};

struct TIMMessageItem;

struct TIMMessageList {
    int count() const { return m_0; }
    const TIMMessageItem &at(int index) const __asm__("FUN_0893dcd4");

    int m_0;
    char m_4[24];
};

struct TIMTimerItem;

struct TIMTimerList {
    int count() const { return m_0; }
    const TIMTimerItem &at(int index) const __asm__("FUN_0893dd44");

    int m_0;
    char m_4[16];
};

struct CSPHTIMTunerSAEvent {
    CSPHTIMTunerSAEvent(int service, short id, int a, int b, int counter, int session);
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
    void put(const TIMMessageItem &value) __asm__("FUN_09112d80");
    void put(const TIMTimerItem &value) __asm__("FUN_09112f68");
    void put(const TIMStatus &value) __asm__("FUN_09113004");
    void put(const TIMMemoUsage &value) __asm__("FUN_09113070");
    void put(const TIMRecordingSettings &value) __asm__("FUN_091130e0");

    char m_4[28];
    int m_kind;
    short m_type;
    char m_38[42];
};

struct CSPHTIMTunerSAAttributes {
    char m_0[100];
    TIMMessageList m_tIMMessageList;
    TIMTimerList m_tIMTimerList;
    TIMStatus m_tIMStatus;
    TIMMemoUsage m_tIMMemoUsage;
    int m_tIMAvailable;
    TIMRecordingSettings m_tIMRecordingSettings;
    int m_tIMMessageListValid;
    int m_tIMStatusValid;
    int m_tIMTimerListValid;
    int m_tIMMemoUsageValid;
    int m_tIMAvailableValid;
    int m_tIMRecordingSettingsValid;
    char m_196[4];
    int m_playbackResult;
};

class CSPHTIMTunerSA {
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
    void onEvent(unsigned id) __asm__("FUN_091137b0");

private:
    const CSPHTIMTunerSAAttributes *attributes() const { return m_attributes; }
    short id() __asm__("FUN_086fcf76");
    const char *name() __asm__("FUN_086fcfd8");
    int flag(int valid) __asm__("FUN_086fcffe");
    int send(CSPHTIMTunerSAEvent *event) __asm__("FUN_086fe934");

    char m_4[176];
    CSPHTIMTunerSAAttributes *m_attributes;
};

static inline CSPHTIMTunerSAEvent *createEvent(int session, const short &id, int counter)
{
    CSPHTIMTunerSAEvent *event = new CSPHTIMTunerSAEvent(22, id, 0, 0, counter, session);
    if (!event)
        hbAssertFailed(964, sourceFile);
    return event;
}

void CSPHTIMTunerSA::onEvent(unsigned id)
{
    CHBTrace trace(&eventTrace);
    if (!m_attributes)
        hbAssertFailed(955, sourceFile);
    CSPHTIMTunerSAEvent *event = createEvent(session(id), this->id(), nextEventCounter());
    if (id == 0x80000000) {
        trace.info(playbackResponse, name(), 2000);
        event->setType(4, 2000);
        event->writeInt32(attributes()->m_playbackResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0xc0000000) {
        event->setType(2, 1);
        int valid = attributes()->m_tIMMessageListValid;
        {
            const TIMMessageList &list = attributes()->m_tIMMessageList;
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
        trace.info(tIMMessageListUpdate, name(), 1, flag(valid));
    } else if (id == 0xc0000002) {
        event->setType(2, 2);
        int valid = attributes()->m_tIMTimerListValid;
        {
            const TIMTimerList &list = attributes()->m_tIMTimerList;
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
        trace.info(tIMTimerListUpdate, name(), 2, flag(valid));
    } else if (id == 0xc0000001) {
        event->setType(2, 3);
        int valid = attributes()->m_tIMStatusValid;
        event->put(attributes()->m_tIMStatus);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(tIMStatusUpdate, name(), 3, flag(valid));
    } else if (id == 0xc0000003) {
        event->setType(2, 4);
        int valid = attributes()->m_tIMMemoUsageValid;
        event->put(attributes()->m_tIMMemoUsage);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(tIMMemoUsageUpdate, name(), 4, flag(valid));
    } else if (id == 0xc0000004) {
        event->setType(2, 5);
        int valid = attributes()->m_tIMAvailableValid;
        event->writeInt32(attributes()->m_tIMAvailable);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(tIMAvailableUpdate, name(), 5, flag(valid));
    } else if (id == 0xc0000005) {
        event->setType(2, 6);
        int valid = attributes()->m_tIMRecordingSettingsValid;
        event->put(attributes()->m_tIMRecordingSettings);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(tIMRecordingSettingsUpdate, name(), 6, flag(valid));
    } else {
        trace.error(unknownEvent, name(), id);
        goto done;
    }
    if (!event)
        hbAssertFailed(1111, sourceFile);
    if (!send(event))
        hbAssertFailed(1113, sourceFile);
    return;
fail:
    if (lockStatus(&saLock) == -1)
        hbAssertFailed(1120, sourceFile);
done:
    if (event)
        event->destroy();
}
