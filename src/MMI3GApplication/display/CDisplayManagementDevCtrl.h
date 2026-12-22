#ifndef CDISPLAYMANAGEMENTDEVCTRL_H
#define CDISPLAYMANAGEMENTDEVCTRL_H

#pragma interface
#include "CHBTrace.h"
#include "CDisplayable.h"
#include "CHBString.h"

enum DisplayRequest {
    REQUEST_SWITCH_CONTEXT = 1,
    REQUEST_SET_OPACITY = 2,
    REQUEST_SET_POSITION = 4,
    REQUEST_GET_DIMENSION = 5,
    REQUEST_TAKE_SCREENSHOT = 6,
    REQUEST_SWITCH_DISPLAY = 7,
    REQUEST_GET_POWER_STATE = 8,
    REQUEST_SET_BRIGHTNESS_OFFSET = 9,
    REQUEST_SET_BRIGHTNESS = 10,
    REQUEST_SET_CONTRAST = 11,
    REQUEST_SET_COLOR = 12,
    REQUEST_SET_TINT = 13,
    REQUEST_GET_BRIGHTNESS = 14,
    REQUEST_GET_CONTRAST = 15,
    REQUEST_GET_COLOR = 16,
    REQUEST_GET_TINT = 17,
    REQUEST_LOCK_SCREEN = 18,
    REQUEST_UNLOCK_SCREEN = 19,
    REQUEST_SHOW_DISPLAYABLE = 20
};

extern const char *const displayableNames[] __asm__("d_095987bc");
extern const char *const lmgrErrorNames[] __asm__("d_09598798");
extern const char sInvalidDisplayableName[] __asm__("s_095958cc");

static inline const char *displayableName(DisplayableID id)
{
    if (id >= DISPLAYABLE_RESERVED && id <= DISPLAYABLE_LAST_ELEMENT)
        return displayableNames[id - 13];
    if (id >= DISPLAYABLE_INVALID && id <= DISPLAYABLE_SPLASHSCREEN)
        return displayableNames[id + 1];
    return sInvalidDisplayableName;
}

class CVideoManagementConsumer {
public:
    virtual ~CVideoManagementConsumer();
    virtual void slot2();

private:
    int m_data[3];
};

class CVideoManagementDevCtrlProxy {
public:
    void requestFocus(const unsigned char &source, const unsigned char &sink, int active) __asm__("FUN_0847ddfc");
    void subscribe(unsigned event, CVideoManagementConsumer *consumer) __asm__("FUN_0847dcac");
    void requestInActivityDetection(const unsigned char &source, const unsigned char &sink) __asm__("FUN_0847deac");
    void setBrightness(const unsigned char &source, const unsigned char &sink, signed char value) __asm__("FUN_0847e000");
    void setContrast(const unsigned char &source, const unsigned char &sink, signed char value) __asm__("FUN_0847e050");
    void setColor(const unsigned char &source, const unsigned char &sink, signed char value) __asm__("FUN_0847e0a0");
    void setTint(const unsigned char &source, const unsigned char &sink, signed char value) __asm__("FUN_0847e0f0");
};

class COnOffDevCtrlProxy {
public:
    void switchDisplay(int on) __asm__("FUN_0876b7ec");
};

class CLogFuncDisplayBrightness {
public:
    int setDesiredBrightness(unsigned char percent) __asm__("FUN_085e6760");
    int send() __asm__("FUN_08c6d43a");
};

class CIOControllerLogDev {
public:
    CLogFuncDisplayBrightness *getDisplayBrightness() __asm__("FUN_08754e68");
};

class CContextSwitch {
public:
    virtual ~CContextSwitch();
    virtual void reset(int force) __asm__("FUN_085e6b80");

    int m_active;
    int m_context;
    int m_display;
    int m_source;
    int m_sink;
    int m_response;
    int m_28;
    int m_failed;
    int m_force;
};

class CSPHDisplayManagementCtrlStub {
public:
    virtual ~CSPHDisplayManagementCtrlStub();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void responseDimension(const DisplayableID &id, const int &width, const int &height);
    virtual void responseSwitchContext(const int &context, const int &display);
    virtual void slot28();
    virtual void slot29();
    virtual void responsePowerState(const int &display, const int &state);
    virtual void responseBrightness(const int &id, const int &display, const int &value);
    virtual void responseContrast(const int &id, const int &display, const int &value);
    virtual void responseColor(const int &id, const int &display, const int &value);
    virtual void responseTint(const int &id, const int &display, const int &value);

    void requestFailed(DisplayRequest request) __asm__("FUN_085f4968");

private:
    int m_data[26];
};

class CDisplayManagementDevCtrlBase {
public:
    virtual ~CDisplayManagementDevCtrlBase();

private:
    int m_data[4];
};

class CDisplayTimerListener {
public:
    virtual ~CDisplayTimerListener();
    virtual void slot2();

private:
    int m_data[3];
};

class CDisplayTimerConsumer {
public:
    virtual ~CDisplayTimerConsumer();
    virtual void slot2();

private:
    int m_data[3];
};

class CIOControllerConsumer {
public:
    virtual ~CIOControllerConsumer();
    virtual void slot2();

private:
    int m_data[3];
};

class CDisplayManagementDevCtrl : public CDisplayManagementDevCtrlBase,
                                  public CSPHDisplayManagementCtrlStub,
                                  public CDisplayTimerListener,
                                  public CDisplayTimerConsumer,
                                  public CVideoManagementConsumer,
                                  public CIOControllerConsumer {
public:
    virtual ~CDisplayManagementDevCtrl();

    int mapVideoSource(const DisplayableID &cid) __asm__("FUN_085e6a98");
    int mapVideoSink(const unsigned &display) __asm__("FUN_085e6b28");

    CDisplayable &getDisplayable(const int &id) __asm__("FUN_085e9048");
    CDisplay &getDisplay(const int &id) __asm__("FUN_085e84c0");
    CDisplayContext &getContext(const int &id) __asm__("FUN_085ea508");

    virtual void onTimer(const int &timer) __asm__("FUN_085e6830");
    virtual void slot3Timer() __asm__("FUN_085e69d8");
    virtual void onVideoManagement() __asm__("FUN_085ead78");
    virtual void onIOController() __asm__("FUN_085e6a14");
    virtual void requestAddDisplayable(const int &context, const DisplayableID &id) __asm__("FUN_085ebe30");
    virtual void requestSwitchContext(const int &context, const int &display) __asm__("FUN_085ead14");
    virtual void requestSetOpacity(const DisplayableID &id, const int &display, const int &opacity) __asm__("FUN_085ea1ac");
    virtual void requestShowInContext(const DisplayableID &id, const int &display, const int &visible) __asm__("FUN_085eb11c");
    virtual void requestSetPosition(const DisplayableID &id, const int &display, const int &x, const int &y) __asm__("FUN_085ea004");
    virtual void requestGetDimension(const DisplayableID &id) __asm__("FUN_085e9e58");
    virtual void requestTakeScreenshot(const int &display, const CHBString &file) __asm__("FUN_085e8d50");
    virtual void requestLockScreen(const int &display) __asm__("FUN_085e8c84");
    virtual void requestUnlockScreen(const int &display) __asm__("FUN_085e8bb8");
    virtual void requestSwitchDisplay(const int &display, const int &state) __asm__("FUN_085e8a88");
    virtual void requestGetPowerState(const int &display) __asm__("FUN_085e89b4");
    virtual void requestSetBrightnessOffset(const int &display, const int &offset) __asm__("FUN_085e8874");
    virtual void requestSetBrightness(const DisplayableID &id, const int &display, const int &value) __asm__("FUN_085e9c90");
    virtual void requestGetBrightness(const DisplayableID &id, const int &display) __asm__("FUN_085e9b04");
    virtual void requestSetContrast(const DisplayableID &id, const int &display, const int &value) __asm__("FUN_085e993c");
    virtual void requestGetContrast(const DisplayableID &id, const int &display) __asm__("FUN_085e97b0");
    virtual void requestSetColor(const DisplayableID &id, const int &display, const int &value) __asm__("FUN_085e95e8");
    virtual void requestGetColor(const DisplayableID &id, const int &display) __asm__("FUN_085e945c");
    virtual void requestSetTint(const DisplayableID &id, const int &display, const int &value) __asm__("FUN_085e9294");
    virtual void requestGetTint(const DisplayableID &id, const int &display) __asm__("FUN_085e9108");
    virtual void requestShowDisplayable(const DisplayableID &id, const int &display) __asm__("FUN_085e8580");
    virtual void requestRestoreContext(const int &display) __asm__("FUN_085eafe0");

    void switchContext(const int &context, const int &display, const int &response) __asm__("FUN_085eacf4");
    void startContextSwitch(const int &context, const int &display, const int &response) __asm__("FUN_085ea5bc");
    void routeVideo(CDisplayContext &context) __asm__("FUN_085eaad4");
    void showContext() __asm__("FUN_085ea7d8");

private:
    int m_state[13];
    CIOControllerLogDev *m_ioController;
    COnOffDevCtrlProxy *m_onOff;
    CVideoManagementDevCtrlProxy *m_videoManagement;
    int m_videoManagementAvailable;
    int m_ioControllerConnected;
    CDisplayable m_invalidDisplayable;
    CDisplay m_invalidDisplay;
    CDisplayContext m_invalidContext;
    CDisplayableMap m_displayables;
    CDisplayMap m_displays;
    CDisplayContextMap m_contexts;
    int m_552[16];
    CContextSwitch m_switch;
    CContextSwitch m_queuedSwitch;
    unsigned char m_pendingSink;
    unsigned char m_pendingSource;
    int m_switchStep;
};

#endif
