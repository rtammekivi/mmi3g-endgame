/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN19CSPHKeyPanelSAEventnwEj=0x0807e738 _ZN19CSPHKeyPanelSAEventC1Eisiiii=0x08700b78 */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");
int nextEventCounter() __asm__("FUN_08700ad0");

extern char saLock __asm__("d_09cf5e04");
extern const CHBTraceInfo eventTrace __asm__("d_09d7f1c0");
extern const char sourceFile[] __asm__("s_099ad404");
extern const char keyUpdate[] __asm__("s_099ad81c");
extern const char encoderUpdate[] __asm__("s_099ad84c");
extern const char unknownEvent[] __asm__("s_099ad880");

struct Key {
    int m_0[3];
};

struct Encoder {
    int m_0[3];
};

struct CSPHKeyPanelSAEvent {
    CSPHKeyPanelSAEvent(int service, short id, int a, int b, int counter, int session);
    void *operator new(unsigned size) throw();
    virtual void destroyInPlace();
    virtual void destroy();
    void setType(int kind, short type)
    {
        m_kind = kind;
        m_type = type;
    }
    void put(const Key &value) __asm__("FUN_090cb950");
    void putInt32(int value) __asm__("FUN_08700a80");
    void put(const Encoder &value) __asm__("FUN_090cb9c8");

    char m_4[28];
    int m_kind;
    short m_type;
    char m_38[42];
};

struct CSPHKeyPanelSAAttributes {
    char m_0[100];
    Key m_key;
    Encoder m_encoder;
    int m_keyValid;
    int m_encoderValid;
};

class CSPHKeyPanelSA {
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
    void onEvent(unsigned id) __asm__("FUN_090cbee0");

private:
    const CSPHKeyPanelSAAttributes *attributes() const { return m_attributes; }
    short id() __asm__("FUN_086fcf76");
    const char *name() __asm__("FUN_086fcfd8");
    int flag(int valid) __asm__("FUN_086fcffe");
    int send(CSPHKeyPanelSAEvent *event) __asm__("FUN_086fe934");

    char m_4[176];
    CSPHKeyPanelSAAttributes *m_attributes;
};

static inline CSPHKeyPanelSAEvent *createEvent(int session, const short &id, int counter)
{
    CSPHKeyPanelSAEvent *event = new CSPHKeyPanelSAEvent(8, id, 0, 0, counter, session);
    if (!event)
        hbAssertFailed(581, sourceFile);
    return event;
}

void CSPHKeyPanelSA::onEvent(unsigned id)
{
    CHBTrace trace(&eventTrace);
    if (!m_attributes)
        hbAssertFailed(572, sourceFile);
    CSPHKeyPanelSAEvent *event = createEvent(session(id), this->id(), nextEventCounter());
    if (id == 0xc0000000) {
        event->setType(2, 1);
        int valid = attributes()->m_keyValid;
        event->put(attributes()->m_key);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(keyUpdate, name(), 1, flag(valid));
    } else if (id == 0xc0000001) {
        event->setType(2, 2);
        int valid = attributes()->m_encoderValid;
        event->put(attributes()->m_encoder);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(encoderUpdate, name(), 2, flag(valid));
    } else {
        trace.error(unknownEvent, name(), id);
        goto done;
    }
    if (!event)
        hbAssertFailed(630, sourceFile);
    if (!send(event))
        hbAssertFailed(632, sourceFile);
    return;
fail:
    if (lockStatus(&saLock) == -1)
        hbAssertFailed(639, sourceFile);
done:
    if (event)
        event->destroy();
}
