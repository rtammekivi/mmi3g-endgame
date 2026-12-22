/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN25CSPHDiagHMIAttribsSAEventnwEj=0x0807e738 _ZN25CSPHDiagHMIAttribsSAEventC1Eisiiii=0x08700b78 */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");
int nextEventCounter() __asm__("FUN_08700ad0");

extern char saLock __asm__("d_09cf5e04");
extern const CHBTraceInfo eventTrace __asm__("d_09d7efe0");
extern const char sourceFile[] __asm__("s_099a9d4c");
extern const char switchUserUpdate[] __asm__("s_099aa3f4");
extern const char deleteMemoryUpdate[] __asm__("s_099aa428");
extern const char hMIStateUpdate[] __asm__("s_099aa460");
extern const char trafficProgramStateUpdate[] __asm__("s_099aa494");
extern const char engineeringMenuStateUpdate[] __asm__("s_099aa4d4");
extern const char popUpFlagUpdate[] __asm__("s_099aa514");
extern const char menuTimeOutUpdate[] __asm__("s_099aa548");
extern const char diagnosticModeUpdate[] __asm__("s_099aa580");
extern const char unitSettingsUpdate[] __asm__("s_099aa5b8");
extern const char testPictureDisplayUpdate[] __asm__("s_099aa5f0");
extern const char sourceSwitchUpdate[] __asm__("s_099aa62c");
extern const char pmlPasswordUpdate[] __asm__("s_099aa664");
extern const char pmlLevelUpdate[] __asm__("s_099aa69c");
extern const char unknownEvent[] __asm__("s_099aa6d0");

struct UnitSettings {
    int m_0[7];
};

struct CSPHDiagHMIAttribsSAEvent {
    CSPHDiagHMIAttribsSAEvent(int service, short id, int a, int b, int counter, int session);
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
    void put(const UnitSettings &value) __asm__("FUN_090c4720");
    void putInt16(unsigned char value) __asm__("FUN_08703dcc");
    void putBool(int value) __asm__("FUN_09052b14");
    template <class T> void writeBool(const T &value) { putBool(value); }

    char m_4[28];
    int m_kind;
    short m_type;
    char m_38[42];
};

struct CSPHDiagHMIAttribsSAAttributes {
    char m_0[100];
    int m_switchUser;
    int m_deleteMemory;
    int m_hMIState;
    int m_trafficProgramState;
    int m_engineeringMenuState;
    int m_popUpFlag;
    unsigned m_menuTimeOut;
    int m_diagnosticMode;
    UnitSettings m_unitSettings;
    unsigned char m_testPictureDisplay;
    int m_sourceSwitch;
    int m_pmlPassword;
    int m_pmlLevel;
    int m_switchUserValid;
    int m_deleteMemoryValid;
    int m_hMIStateValid;
    int m_trafficProgramStateValid;
    int m_engineeringMenuStateValid;
    int m_popUpFlagValid;
    int m_menuTimeOutValid;
    int m_diagnosticModeValid;
    int m_unitSettingsValid;
    int m_testPictureDisplayValid;
    int m_sourceSwitchValid;
    int m_pmlPasswordValid;
    int m_pmlLevelValid;
};

class CSPHDiagHMIAttribsSA {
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
    void onEvent(unsigned id) __asm__("FUN_090c4c84");

private:
    const CSPHDiagHMIAttribsSAAttributes *attributes() const { return m_attributes; }
    short id() __asm__("FUN_086fcf76");
    const char *name() __asm__("FUN_086fcfd8");
    int flag(int valid) __asm__("FUN_086fcffe");
    int send(CSPHDiagHMIAttribsSAEvent *event) __asm__("FUN_086fe934");

    char m_4[176];
    CSPHDiagHMIAttribsSAAttributes *m_attributes;
};

static inline CSPHDiagHMIAttribsSAEvent *createEvent(int session, const short &id, int counter)
{
    CSPHDiagHMIAttribsSAEvent *event = new CSPHDiagHMIAttribsSAEvent(60, id, 0, 0, counter, session);
    if (!event)
        hbAssertFailed(595, sourceFile);
    return event;
}

void CSPHDiagHMIAttribsSA::onEvent(unsigned id)
{
    CHBTrace trace(&eventTrace);
    if (!m_attributes)
        hbAssertFailed(586, sourceFile);
    CSPHDiagHMIAttribsSAEvent *event = createEvent(session(id), this->id(), nextEventCounter());
    if (id == 0xc0000000) {
        event->setType(2, 1);
        int valid = attributes()->m_switchUserValid;
        event->writeInt32(attributes()->m_switchUser);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(switchUserUpdate, name(), 1, flag(valid));
    } else if (id == 0xc0000001) {
        event->setType(2, 2);
        int valid = attributes()->m_deleteMemoryValid;
        event->writeInt32(attributes()->m_deleteMemory);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(deleteMemoryUpdate, name(), 2, flag(valid));
    } else if (id == 0xc0000002) {
        event->setType(2, 3);
        int valid = attributes()->m_hMIStateValid;
        event->writeInt32(attributes()->m_hMIState);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(hMIStateUpdate, name(), 3, flag(valid));
    } else if (id == 0xc0000003) {
        event->setType(2, 4);
        int valid = attributes()->m_trafficProgramStateValid;
        event->writeInt32(attributes()->m_trafficProgramState);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(trafficProgramStateUpdate, name(), 4, flag(valid));
    } else if (id == 0xc0000004) {
        event->setType(2, 5);
        int valid = attributes()->m_engineeringMenuStateValid;
        event->writeInt32(attributes()->m_engineeringMenuState);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(engineeringMenuStateUpdate, name(), 5, flag(valid));
    } else if (id == 0xc0000005) {
        event->setType(2, 6);
        int valid = attributes()->m_popUpFlagValid;
        event->writeInt32(attributes()->m_popUpFlag);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(popUpFlagUpdate, name(), 6, flag(valid));
    } else if (id == 0xc0000006) {
        event->setType(2, 7);
        int valid = attributes()->m_menuTimeOutValid;
        event->writeInt64(attributes()->m_menuTimeOut);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(menuTimeOutUpdate, name(), 7, flag(valid));
    } else if (id == 0xc0000007) {
        event->setType(2, 8);
        int valid = attributes()->m_diagnosticModeValid;
        event->writeInt32(attributes()->m_diagnosticMode);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(diagnosticModeUpdate, name(), 8, flag(valid));
    } else if (id == 0xc0000008) {
        event->setType(2, 9);
        int valid = attributes()->m_unitSettingsValid;
        event->put(attributes()->m_unitSettings);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(unitSettingsUpdate, name(), 9, flag(valid));
    } else if (id == 0xc0000009) {
        event->setType(2, 10);
        int valid = attributes()->m_testPictureDisplayValid;
        event->putInt16(attributes()->m_testPictureDisplay);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(testPictureDisplayUpdate, name(), 10, flag(valid));
    } else if (id == 0xc000000a) {
        event->setType(2, 11);
        int valid = attributes()->m_sourceSwitchValid;
        event->writeInt32(attributes()->m_sourceSwitch);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(sourceSwitchUpdate, name(), 11, flag(valid));
    } else if (id == 0xc000000b) {
        event->setType(2, 12);
        int valid = attributes()->m_pmlPasswordValid;
        event->writeBool(attributes()->m_pmlPassword);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(pmlPasswordUpdate, name(), 12, flag(valid));
    } else if (id == 0xc000000c) {
        event->setType(2, 13);
        int valid = attributes()->m_pmlLevelValid;
        event->writeBool(attributes()->m_pmlLevel);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(pmlLevelUpdate, name(), 13, flag(valid));
    } else {
        trace.error(unknownEvent, name(), id);
        goto done;
    }
    if (!event)
        hbAssertFailed(820, sourceFile);
    if (!send(event))
        hbAssertFailed(822, sourceFile);
    return;
fail:
    if (lockStatus(&saLock) == -1)
        hbAssertFailed(829, sourceFile);
done:
    if (event)
        event->destroy();
}
