#ifndef CDISPLAYMANAGEMENTPRESCTRL_H
#define CDISPLAYMANAGEMENTPRESCTRL_H

#pragma interface

#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char fileName[] __asm__("s_096a2144");
extern const char devCtrlName[] __asm__("s_096a2164");
extern const char persistenceName[] __asm__("s_096a2180");
extern const char *const displayableNames[] __asm__("d_096a4100");
extern const char *const specialDisplayableNames[] __asm__("d_096a40f8");
extern const char *const powerStateNames[] __asm__("d_096a4144");
extern const char nameInvalid[] __asm__("s_096a2004");
extern const char nameUnknown[] __asm__("s_096a2430");

struct CHBStringData {
    int m_0[4];
    char m_10;
    char m_text[1];
};

class CHBString {
public:
    const char *text() const { return m_data->m_text; }

private:
    CHBStringData *m_data;
};

class CHBClient_0871a370;

struct CPersistenceMessage {
    int m_0[6];
    int m_result;
    int m_id;
};

class CDisplayableList {
public:
    ~CDisplayableList();
    const int &at(int index) const __asm__("FUN_080a0610");
    void append(const int &displayable) __asm__("FUN_085e7904");

    int m_count;
    int m_4[3];
};

struct SContext {
    SContext();

    int m_id;
    CDisplayableList m_displayables;
};

class CContextList {
public:
    const SContext &at(int index) const __asm__("FUN_088cf6f0");

    int m_count;
    int m_4[7];
};

class CServiceContextList {
public:
    CServiceContextList();
    ~CServiceContextList();
    void append(const SContext &context) __asm__("FUN_085ec7b0");

    int m_0[8];
};

class CSPHPersistenceClientBaseBroker {
public:
    static CSPHPersistenceClientBaseBroker *attach(const char *name) __asm__("FUN_0871951c");
    void request(int id, CHBClient_0871a370 *client) __asm__("FUN_087195f0");
    void cancel(int id, CHBClient_0871a370 *client) __asm__("FUN_08719604");
    void requestReadInt(int nameSpace, long long key) __asm__("FUN_087196d0");

    const int &nameSpace() const { return m_nameSpace; }
    const long long &key() const { return m_key; }
    const int &intValue() const { return m_int; }

private:
    int m_0[37];
    int m_nameSpace;
    long long m_key;
    int m_result;
    int m_int;
};

class CHBDebugClient {
public:
    CHBDebugClient();
    virtual ~CHBDebugClient();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual void a19();
    virtual void a20();
    virtual void a21();
    virtual void a22();
    virtual void a23();
    virtual void a24();
    virtual void responseSplashscreenSet() __asm__("FUN_088ce2c0");
    virtual void a26();
    virtual void a27();
    virtual void a28();
    virtual void a29();
    virtual void a30();
    virtual void a31();
    virtual void a32();
    virtual void a33();
    virtual void a34();
    virtual void a35();
    virtual void a36();
    virtual void a37();
    virtual void a38();
    virtual void a39();
    virtual void a40();
    virtual void a41();
    virtual void a42();
    virtual void a43();
    virtual void a44();
    virtual void a45();
    virtual void a46();
    virtual void a47();
    virtual void a48();
    virtual void a49();
    virtual void a50();
    virtual void a51();
    virtual void a52();
    virtual void a53();
    virtual void a54();
    virtual void a55();
    int m_4[4];
};

class CSPHDisplayManagementStub {
public:
    CSPHDisplayManagementStub();
    virtual ~CSPHDisplayManagementStub();
    virtual void b2();
    virtual void b3();
    virtual void b4();
    virtual void b5();
    virtual void b6();
    virtual void b7();
    virtual void b8();
    virtual void b9();
    virtual void b10();
    virtual void b11();
    virtual void b12();
    virtual void b13();
    virtual void b14();
    virtual void b15();
    virtual void b16();
    virtual void b17();
    virtual void b18();
    virtual void b19();
    virtual void b20();
    virtual void b21();
    virtual void b22();
    virtual void b23();
    virtual void b24();
    virtual void b25();
    virtual void b26();
    virtual void b27();
    virtual void b28();
    virtual void b29();
    virtual void b30();
    virtual void b31();
    virtual void b32();
    virtual void b33();
    virtual void b34();
    int m_4[26];
};

class CSPHSplashscreenStub {
public:
    CSPHSplashscreenStub();
    virtual ~CSPHSplashscreenStub();
    void responseCheckSetSplashscreen() __asm__("FUN_088d3904");
    void requestCheckSetSplashscreenFailed(int error) __asm__("FUN_088d3864");
    virtual void c2();
    virtual void c3();
    virtual void c4();
    virtual void c5();
    virtual void c6();
    virtual void c7();
    int m_4[26];
};

class CSPHDisplayManagementInternalStub {
public:
    CSPHDisplayManagementInternalStub();
    virtual ~CSPHDisplayManagementInternalStub();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    int m_4[26];
};

class CHBClient {
public:
    virtual ~CHBClient();
    virtual void e2();
    virtual void e3();
    virtual void e4();
    virtual void e5();
    virtual void e6();
    virtual void e7();
    virtual void e8();
    virtual void e9();
    virtual void e10();
    virtual void e11();
    virtual void e12();
    virtual void e13();
    virtual void e14();
    virtual void e15();
    virtual void e16();
    virtual void e17();
    virtual void e18();
    virtual void e19();
    virtual void e20();
    virtual void e21();
    virtual void e22();
    virtual void e23();
    virtual void e24();
    virtual void e25();
    virtual void e26();
    virtual void e27();
    virtual void e28();
    virtual void e29();
    virtual void e30();
    virtual void e31();
    virtual void e32();
    virtual void e33();
    virtual void e34();
    virtual void e35();
    virtual void e36();
    int m_4[3];
};

class CHBListener {
public:
    virtual ~CHBListener();
    virtual void onAttach();
    virtual void onDetach();
};

class CDisplayManagementDevCtrlClient : public CHBClient, public CHBListener {
public:
    CDisplayManagementDevCtrlClient(const char *name);
    virtual ~CDisplayManagementDevCtrlClient();
    void request(int id, int on) __asm__("FUN_090814ac");
    void requestDeclareContexts(const CServiceContextList &contexts) __asm__("FUN_088cc914");
    void requestFadeToOpacity(const int &displayable, int display, int opacity, int time) __asm__("FUN_088cc9b0");
    void requestSetPosition(const int &displayable, int display, int x, int y) __asm__("FUN_088cc9e8");
    void requestSetOpacity(const int &displayable, int opacity, int display) __asm__("FUN_088cc97c");
    int requestExtents(const int &displayable) __asm__("FUN_088cca20");
    void requestTakeScreenshot(int display, const CHBString &path) __asm__("FUN_088cca60");
    void requestLockDisplay(int display) __asm__("FUN_088cca94");
    void requestSwitchDisplayPower(int display, const int &state) __asm__("FUN_088ccafc");
    void requestSetDisplayBrightness(int display, int brightness) __asm__("FUN_088ccb70");
    void requestSetBrightness(const int &displayable, int display, int value) __asm__("FUN_088ccba4");
    int requestGetBrightness(const int &displayable, int display) __asm__("FUN_088ccbd8");
    void requestSetContrast(const int &displayable, int display, int value) __asm__("FUN_088ccc1c");
    int requestGetContrast(const int &displayable, int display) __asm__("FUN_088ccc50");
    void requestSetColor(const int &displayable, int display, int value) __asm__("FUN_088ccc94");
    int requestGetColor(const int &displayable, int display) __asm__("FUN_088cccc8");
    void requestSetTint(const int &displayable, int display, int value) __asm__("FUN_088ccd0c");
    int requestGetTint(const int &displayable, int display) __asm__("FUN_088ccd40");
    void requestShowDisplayable(const int &displayable, int display) __asm__("FUN_088ccd84");
    void requestRestoreContext(int display) __asm__("FUN_088ccdb8");

    int m_14[2];
};

class CHBClient_0871a370 {
public:
    CHBClient_0871a370();
    virtual ~CHBClient_0871a370();
    virtual void onMessage(void *msg);
    int m_4[3];
};

class CDisplayManagementPresCtrl : public CHBDebugClient,
                                   public CSPHDisplayManagementStub,
                                   public CSPHSplashscreenStub,
                                   public CSPHDisplayManagementInternalStub,
                                   public CDisplayManagementDevCtrlClient,
                                   public CHBClient_0871a370 {
public:
    CDisplayManagementPresCtrl();
    virtual ~CDisplayManagementPresCtrl();
    int mapDisplayable(const int &displayable) __asm__("FUN_088cd258");
    int mapDisplayState(const int &state) __asm__("FUN_088cd878");
    void requestExtents(const int &displayable) __asm__("FUN_088cd370");
    void requestSetPosition(const int &displayable, const int &display, const int &x, const int &y)
        __asm__("FUN_088cd430");
    void requestFadeToOpacity(const int &displayable, const int &display, const int &opacity, const int &time)
        __asm__("FUN_088cd518");
    void requestSetOpacity(const int &displayable, const int &opacity, const int &display) __asm__("FUN_088cd600");
    void requestTakeScreenshot(const int &display, const CHBString &path) __asm__("FUN_088cd6d8");
    void requestLockDisplay(const int &display) __asm__("FUN_088cd7b4");
    void requestSwitchDisplayPower(const int &display, const int &state) __asm__("FUN_088cd8f4");
    void requestSetDisplayBrightness(const int &display, const int &brightness) __asm__("FUN_088cda08");
    void requestSetBrightness(const int &displayable, const int &value) __asm__("FUN_088cda7c");
    void requestGetBrightness(const int &displayable) __asm__("FUN_088cdb48");
    void requestSetContrast(const int &displayable, const int &value) __asm__("FUN_088cdc08");
    void requestGetContrast(const int &displayable) __asm__("FUN_088cdcd4");
    void requestSetColor(const int &displayable, const int &value) __asm__("FUN_088cdd94");
    void requestGetColor(const int &displayable) __asm__("FUN_088cde60");
    void requestSetTint(const int &displayable, const int &value) __asm__("FUN_088cdf20");
    void requestGetTint(const int &displayable) __asm__("FUN_088cdfec");
    void requestShowDisplayable(const int &displayable, const int &display) __asm__("FUN_088ce0b0");
    void requestRestoreContext(const int &display) __asm__("FUN_088ce184");
    void requestCheckSetSplashscreen() __asm__("FUN_088ce1dc");
    virtual void responseSplashscreenSet() __asm__("FUN_088ce2c0");
    void setSplashscreen() __asm__("FUN_088cefc0");
    void processPersistenceEvent(const CPersistenceMessage *msg) __asm__("FUN_088cf2a0");
    void requestDeclareContexts(const CContextList &contexts) __asm__("FUN_088cf734");

    void requestNotification(int id, CHBClient_0871a370 *client) { m_persistence->request(id, client); }
    void cancelNotification(int id, CHBClient_0871a370 *client) { m_persistence->cancel(id, client); }

    CSPHPersistenceClientBaseBroker *m_persistence;
    int m_lineCoding;
    int m_modelCoding;
    int m_derivatCoding;
    int m_pendingReads;
};

static inline const char *displayableName(const int &displayable)
{
    if (displayable >= 15 && displayable <= 33)
        return displayableNames[displayable - 15];
    if (displayable >= -1 && displayable <= 0)
        return specialDisplayableNames[displayable + 1];
    return nameInvalid;
}

#endif
