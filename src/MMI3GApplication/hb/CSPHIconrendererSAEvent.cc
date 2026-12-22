/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN23CSPHIconrendererSAEventnwEj=0x0807e738 _ZN23CSPHIconrendererSAEventC1Eisiiii=0x08700b78 */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");
int nextEventCounter() __asm__("FUN_08700ad0");

extern char saLock __asm__("d_09cf5e04");
extern const CHBTraceInfo eventTrace __asm__("d_09d7dd40");
extern const char sourceFile[] __asm__("s_09985e18");
extern const char resourceIdForTMCEventIconResponse[] __asm__("s_09986438");
extern const char resourceIdForPOIIconResponse[] __asm__("s_0998647c");
extern const char renderingInformationForRoadIconResponse[] __asm__("s_099864bc");
extern const char unknownEvent[] __asm__("s_09986508");

struct RenderingInformationForRoadIconValue2 {
    int m_0[1];
};

struct CSPHIconrendererSAEvent {
    CSPHIconrendererSAEvent(int service, short id, int a, int b, int counter, int session);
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
    void put(const RenderingInformationForRoadIconValue2 &value) __asm__("FUN_09051944");

    char m_4[28];
    int m_kind;
    short m_type;
    char m_38[42];
};

struct CSPHIconrendererSAAttributes {
    char m_0[108];
    int m_resourceIdForTMCEventIconResult;
    RenderingInformationForRoadIconValue2 m_renderingInformationForRoadIconValue2;
};

class CSPHIconrendererSA {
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
    void onEvent(unsigned id) __asm__("FUN_09051f0c");

private:
    const CSPHIconrendererSAAttributes *attributes() const { return m_attributes; }
    short id() __asm__("FUN_086fcf76");
    const char *name() __asm__("FUN_086fcfd8");
    int flag(int valid) __asm__("FUN_086fcffe");
    int send(CSPHIconrendererSAEvent *event) __asm__("FUN_086fe934");

    char m_4[176];
    CSPHIconrendererSAAttributes *m_attributes;
};

static inline CSPHIconrendererSAEvent *createEvent(int session, const short &id, int counter)
{
    CSPHIconrendererSAEvent *event = new CSPHIconrendererSAEvent(57, id, 0, 0, counter, session);
    if (!event)
        hbAssertFailed(607, sourceFile);
    return event;
}

void CSPHIconrendererSA::onEvent(unsigned id)
{
    CHBTrace trace(&eventTrace);
    if (!m_attributes)
        hbAssertFailed(598, sourceFile);
    CSPHIconrendererSAEvent *event = createEvent(session(id), this->id(), nextEventCounter());
    if (id == 0x80000000) {
        trace.info(resourceIdForTMCEventIconResponse, name(), 2000);
        event->setType(4, 2000);
        event->writeInt32(attributes()->m_resourceIdForTMCEventIconResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000001) {
        trace.info(resourceIdForPOIIconResponse, name(), 2001);
        event->setType(4, 2001);
        event->writeInt32(attributes()->m_resourceIdForTMCEventIconResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000002) {
        trace.info(renderingInformationForRoadIconResponse, name(), 2002);
        event->setType(4, 2002);
        event->writeInt32(attributes()->m_resourceIdForTMCEventIconResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->put(attributes()->m_renderingInformationForRoadIconValue2);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else {
        trace.error(unknownEvent, name(), id);
        goto done;
    }
    if (!event)
        hbAssertFailed(665, sourceFile);
    if (!send(event))
        hbAssertFailed(667, sourceFile);
    return;
fail:
    if (lockStatus(&saLock) == -1)
        hbAssertFailed(674, sourceFile);
done:
    if (event)
        event->destroy();
}
