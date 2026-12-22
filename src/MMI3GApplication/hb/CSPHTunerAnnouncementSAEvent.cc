/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN28CSPHTunerAnnouncementSAEventnwEj=0x0807e738 _ZN28CSPHTunerAnnouncementSAEventC1Eisiiii=0x08700b78 */
#include "CHBString.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");
int nextEventCounter() __asm__("FUN_08700ad0");

extern char saLock __asm__("d_09cf5e04");
extern const CHBTraceInfo eventTrace __asm__("d_09d7ff80");
extern const char sourceFile[] __asm__("s_099cd268");
extern const char filterUpdate[] __asm__("s_099cd764");
extern const char availabilityUpdate[] __asm__("s_099cd794");
extern const char statusUpdate[] __asm__("s_099cd7cc");
extern const char stationNameUpdate[] __asm__("s_099cd7fc");
extern const char unknownEvent[] __asm__("s_099cd834");

struct CSPHTunerAnnouncementSAEvent {
    CSPHTunerAnnouncementSAEvent(int service, short id, int a, int b, int counter, int session);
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

    char m_4[28];
    int m_kind;
    short m_type;
    char m_38[42];
};

struct CSPHTunerAnnouncementSAAttributes {
    char m_0[100];
    unsigned short m_filter;
    unsigned short m_availability;
    int m_status;
    CHBString m_stationName;
    int m_filterValid;
    int m_availabilityValid;
    int m_statusValid;
    int m_stationNameValid;
};

class CSPHTunerAnnouncementSA {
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
    void onEvent(unsigned id) __asm__("FUN_09117d50");

private:
    const CSPHTunerAnnouncementSAAttributes *attributes() const { return m_attributes; }
    short id() __asm__("FUN_086fcf76");
    const char *name() __asm__("FUN_086fcfd8");
    int flag(int valid) __asm__("FUN_086fcffe");
    int send(CSPHTunerAnnouncementSAEvent *event) __asm__("FUN_086fe934");

    char m_4[176];
    CSPHTunerAnnouncementSAAttributes *m_attributes;
};

static inline CSPHTunerAnnouncementSAEvent *createEvent(int session, const short &id, int counter)
{
    CSPHTunerAnnouncementSAEvent *event = new CSPHTunerAnnouncementSAEvent(34, id, 0, 0, counter, session);
    if (!event)
        hbAssertFailed(500, sourceFile);
    return event;
}

void CSPHTunerAnnouncementSA::onEvent(unsigned id)
{
    CHBTrace trace(&eventTrace);
    if (!m_attributes)
        hbAssertFailed(491, sourceFile);
    CSPHTunerAnnouncementSAEvent *event = createEvent(session(id), this->id(), nextEventCounter());
    if (id == 0xc0000000) {
        event->setType(2, 1);
        int valid = attributes()->m_filterValid;
        event->putInt32(attributes()->m_filter);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(filterUpdate, name(), 1, flag(valid));
    } else if (id == 0xc0000001) {
        event->setType(2, 2);
        int valid = attributes()->m_availabilityValid;
        event->putInt32(attributes()->m_availability);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(availabilityUpdate, name(), 2, flag(valid));
    } else if (id == 0xc0000002) {
        event->setType(2, 3);
        int valid = attributes()->m_statusValid;
        event->writeInt32(attributes()->m_status);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(statusUpdate, name(), 3, flag(valid));
    } else if (id == 0xc0000003) {
        event->setType(2, 4);
        int valid = attributes()->m_stationNameValid;
        event->putString(attributes()->m_stationName);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(stationNameUpdate, name(), 4, flag(valid));
    } else {
        trace.error(unknownEvent, name(), id);
        goto done;
    }
    if (!event)
        hbAssertFailed(581, sourceFile);
    if (!send(event))
        hbAssertFailed(583, sourceFile);
    return;
fail:
    if (lockStatus(&saLock) == -1)
        hbAssertFailed(590, sourceFile);
done:
    if (event)
        event->destroy();
}
