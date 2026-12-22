/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN19CSpeechAnnouncementC1Ev=0x082f1968 memset=0x0804b7cc strlen=0x0804cc08 strncmp=0x0804b0cc */

extern const char upperPrefix[] __asm__("s_09485e40");
extern const char lowerPrefix[] __asm__("s_09485e44");
extern const char otherComponent[] __asm__("s_09485e48");
extern const char naviHelp[] __asm__("s_09485e70");
extern const char calledAll[] __asm__("s_09485f40");
extern const char calledOne[] __asm__("s_09485f54");

#include "CSecDriver.h"
#include "CSpeechAnnouncement.h"

extern "C" void *memset(void *memory, int value, unsigned size);

class CNaviComponent;

struct SGuidanceData {
    int m_0[108];
};

class CMapSignal {
public:
    typedef void (*FHandler)(CNaviComponent *component, int first, int second);

    void connect(FHandler handler, CNaviComponent *component) __asm__("FUN_08304504");
    void call(int first, int second) __asm__("FUN_08304812");

private:
    FHandler m_handler;
    CNaviComponent *m_component;
};

class CGuidanceStartSignal {
public:
    typedef void (*FHandler)(CNaviComponent *component, int first, int second);

    void connect(FHandler handler, CNaviComponent *component) __asm__("FUN_08304516");
    void call(int first, int second) __asm__("FUN_083047e2");

private:
    FHandler m_handler;
    CNaviComponent *m_component;
};

class CGuidanceDataSignal {
public:
    typedef void (*FHandler)(CNaviComponent *component, const SGuidanceData *data);

    void connect(FHandler handler, CNaviComponent *component) __asm__("FUN_08304528");
    void call(const SGuidanceData *data) __asm__("FUN_083047fa");

private:
    FHandler m_handler;
    CNaviComponent *m_component;
};

class CGuidanceStopSignal {
public:
    typedef void (*FHandler)(CNaviComponent *component, int reason);

    void connect(FHandler handler, CNaviComponent *component) __asm__("FUN_0830453a");
    void call(int reason) __asm__("FUN_083047bc");

private:
    FHandler m_handler;
    CNaviComponent *m_component;
};

class CAnnouncementSignal {
public:
    typedef void (*FHandler)(CNaviComponent *component, const CSpeechAnnouncement *announcement);

    void connect(FHandler handler, CNaviComponent *component) __asm__("FUN_0830454c");
    void call(const CSpeechAnnouncement *announcement) __asm__("FUN_082baff4");

private:
    FHandler m_handler;
    CNaviComponent *m_component;
};

class CNaviMap {
public:
    virtual void start();

    CMapSignal m_signal;
};

class CNaviGuidance {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void start();

    CGuidanceStartSignal m_startSignal;
    CGuidanceDataSignal m_dataSignal;
    int m_20[2];
    CGuidanceStopSignal m_stopSignal;
};

class CNaviDestination {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void start();
};

class CNaviAnnouncer {
public:
    virtual void start();

    CAnnouncementSignal m_signal;
};

class CNaviPosition {
public:
    virtual void vf0();
    virtual void start();
};

class CNaviComponent {
public:
    virtual void vf0();
    virtual void vf1();
    virtual CNaviMap *map();
    virtual void createMap();
    virtual void vf4();
    virtual CNaviGuidance *guidance();
    virtual void createGuidance();
    virtual void vf7();
    virtual CNaviDestination *destination();
    virtual void createDestination();
    virtual void vf10();
    virtual CNaviAnnouncer *announcer();
    virtual void createAnnouncer();
    virtual void vf13();
    virtual CNaviPosition *position();
    virtual void createPosition();
    void connect() __asm__("FUN_08304560");

private:
    int m_isConnected;
};

CNaviComponent *naviComponent() __asm__("FUN_08304464");
void onMapSignal(CNaviComponent *component, int first, int second) __asm__("FUN_08304690");
void onGuidanceStarted(CNaviComponent *component, int first, int second) __asm__("FUN_083046bc");
void onGuidanceData(CNaviComponent *component, const SGuidanceData *data) __asm__("FUN_083046e8");
void onGuidanceStopped(CNaviComponent *component, int reason) __asm__("FUN_0830470c");
void onAnnouncement(CNaviComponent *component, const CSpeechAnnouncement *announcement) __asm__("FUN_08304730");
void prepareAnnouncement(CSpeechAnnouncement *announcement, int kind) __asm__("FUN_083047d4");
void updateRoute(int first, int second) __asm__("FUN_08ea2c04");
unsigned wideCharacter(unsigned character) __asm__("FUN_08e7e660");
int encodeCharacter(unsigned character, char *bytes, int *count) __asm__("FUN_08e7e5c4");

unsigned textLength(const char *text) __asm__("strlen");
void callSignals(int signal) __asm__("FUN_0830482c");
const char *executeNaviCommand(const char *command) __asm__("FUN_08304944");
void textToMultibyte(const char *text, CSecText &converted) __asm__("FUN_08304264");

void CNaviComponent::connect()
{
    if (m_isConnected)
        return;
    m_isConnected = 1;
    createMap();
    createGuidance();
    createDestination();
    createAnnouncer();
    createPosition();
    map()->start();
    guidance()->start();
    destination()->start();
    announcer()->start();
    position()->start();
    map()->m_signal.connect(onMapSignal, this);
    guidance()->m_startSignal.connect(onGuidanceStarted, this);
    guidance()->m_dataSignal.connect(onGuidanceData, this);
    guidance()->m_stopSignal.connect(onGuidanceStopped, this);
    announcer()->m_signal.connect(onAnnouncement, this);
}

void callSignals(int signal)
{
    CNaviComponent *component = naviComponent();
    CNaviMap *map = component->map();
    CNaviGuidance *guidance = component->guidance();
    CNaviAnnouncer *announcer = component->announcer();
    int isAll;
    int isCalled = signal == 1;
    isAll = signal == -1;
    if (isCalled |= isAll)
        guidance->m_startSignal.call(0, 1);
    if (isCalled = (signal == 2) | isAll)
        guidance->m_stopSignal.call(4);
    if (isCalled = (signal == 3) | isAll) {
        SGuidanceData data;
        memset(&data, 0, sizeof(data));
        guidance->m_dataSignal.call(&data);
    }
    if (isCalled = (signal == 4) | isAll) {
        map->m_signal.call(1, 1);
        updateRoute(0, 0);
    }
    isCalled = signal == 5;
    isCalled |= isAll;
    if (isCalled) {
        CSpeechAnnouncement announcement;
        prepareAnnouncement(&announcement, 41);
        announcer->m_signal.call(&announcement);
    }
}

const char *executeNaviCommand(const char *command)
{
    int signal = 0;
    int position = textLength(upperPrefix);
    if (!strncmp(command, upperPrefix, textLength(upperPrefix)) || !strncmp(command, lowerPrefix, textLength(lowerPrefix))) {
        if (command[position] == '?')
            return naviHelp;
        while (command[position]) {
            unsigned digit = command[position] - '0';
            if (digit <= 9)
                signal = signal * 10 + digit;
            position++;
        }
        if (!signal) {
            callSignals(-1);
            return calledAll;
        }
        callSignals(signal);
        return calledOne;
    }
    return otherComponent;
}

void textToMultibyte(const char *text, CSecText &converted)
{
    int length = text ? strlen(text) : 0;
    if (!text)
        return;
    for (int i = 0; i < length; i++) {
        char bytes[8];
        int count;
        encodeCharacter(wideCharacter((unsigned char)text[i]), bytes, &count);
        converted.appendBytes(bytes, count);
    }
}
