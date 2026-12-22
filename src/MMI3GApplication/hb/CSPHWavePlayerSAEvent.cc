/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN21CSPHWavePlayerSAEventnwEj=0x0807e738 _ZN21CSPHWavePlayerSAEventC1Eisiiii=0x08700b78 */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");
int nextEventCounter() __asm__("FUN_08700ad0");

extern char saLock __asm__("d_09cf5e04");
extern const CHBTraceInfo eventTrace __asm__("d_09d80160");
extern const char sourceFile[] __asm__("s_099d0d34");
extern const char setPlayToneResponse[] __asm__("s_099d12d0");
extern const char audioTriggerResponse[] __asm__("s_099d1308");
extern const char playToneInfoUpdate[] __asm__("s_099d1340");
extern const char audioRequestUpdate[] __asm__("s_099d1378");
extern const char unknownEvent[] __asm__("s_099d13b0");

struct CSPHWavePlayerSAEvent {
    CSPHWavePlayerSAEvent(int service, short id, int a, int b, int counter, int session);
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

    char m_4[28];
    int m_kind;
    short m_type;
    char m_38[42];
};

struct CSPHWavePlayerSAAttributes {
    char m_0[100];
    short m_playToneInfo;
    int m_audioRequest;
    int m_playToneInfoValid;
    int m_audioRequestValid;
    char m_116[8];
    int m_setPlayToneResult;
    int m_audioTriggerResult;
};

class CSPHWavePlayerSA {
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
    void onEvent(unsigned id) __asm__("FUN_09120b94");

private:
    const CSPHWavePlayerSAAttributes *attributes() const { return m_attributes; }
    short id() __asm__("FUN_086fcf76");
    const char *name() __asm__("FUN_086fcfd8");
    int flag(int valid) __asm__("FUN_086fcffe");
    int send(CSPHWavePlayerSAEvent *event) __asm__("FUN_086fe934");

    char m_4[176];
    CSPHWavePlayerSAAttributes *m_attributes;
};

static inline CSPHWavePlayerSAEvent *createEvent(int session, const short &id, int counter)
{
    CSPHWavePlayerSAEvent *event = new CSPHWavePlayerSAEvent(21, id, 0, 0, counter, session);
    if (!event)
        hbAssertFailed(524, sourceFile);
    return event;
}

void CSPHWavePlayerSA::onEvent(unsigned id)
{
    CHBTrace trace(&eventTrace);
    if (!m_attributes)
        hbAssertFailed(515, sourceFile);
    CSPHWavePlayerSAEvent *event = createEvent(session(id), this->id(), nextEventCounter());
    if (id == 0x80000001) {
        trace.info(setPlayToneResponse, name(), 2000);
        event->setType(4, 2000);
        event->writeInt32(attributes()->m_setPlayToneResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000000) {
        trace.info(audioTriggerResponse, name(), 2001);
        event->setType(4, 2001);
        event->writeInt32(attributes()->m_audioTriggerResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0xc0000000) {
        event->setType(2, 1);
        int valid = attributes()->m_playToneInfoValid;
        event->putInt16(attributes()->m_playToneInfo);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(playToneInfoUpdate, name(), 1, flag(valid));
    } else if (id == 0xc0000001) {
        event->setType(2, 2);
        int valid = attributes()->m_audioRequestValid;
        event->writeInt32(attributes()->m_audioRequest);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(audioRequestUpdate, name(), 2, flag(valid));
    } else {
        trace.error(unknownEvent, name(), id);
        goto done;
    }
    if (!event)
        hbAssertFailed(599, sourceFile);
    if (!send(event))
        hbAssertFailed(601, sourceFile);
    return;
fail:
    if (lockStatus(&saLock) == -1)
        hbAssertFailed(608, sourceFile);
done:
    if (event)
        event->destroy();
}
