#ifndef CDISPLAYMANAGEMENTDEVCTRL_H
#define CDISPLAYMANAGEMENTDEVCTRL_H

#pragma interface
#include "CHBTrace.h"
#include "CDisplayable.h"

enum DisplayableID {
    DISPLAYABLE_INVALID = -1,
    DISPLAYABLE_SPLASHSCREEN = 0,
    DISPLAYABLE_RESERVED = 15,
    DISPLAYABLE_HMI = 16,
    DISPLAYABLE_REAR_VIEW_CAMERA = 17,
    DISPLAYABLE_BROWSER = 18,
    DISPLAYABLE_MAP_VIEWER = 19,
    DISPLAYABLE_MAP_ROUTE_GUIDANCE = 20,
    DISPLAYABLE_MAP_INTERSECTION_VIEW = 21,
    DISPLAYABLE_MAP_3D_INTERSECTION_VIEW = 22,
    DISPLAYABLE_MAP_JUNCTION_VIEW = 23,
    DISPLAYABLE_MAP_LANDMARK_VIEW = 24,
    DISPLAYABLE_DVD_VIDEO = 25,
    DISPLAYABLE_TV_TUNER = 26,
    DISPLAYABLE_AMI = 27,
    DISPLAYABLE_OPS = 28,
    DISPLAYABLE_TV_AUX1 = 29,
    DISPLAYABLE_TV_AUX2 = 30,
    DISPLAYABLE_TV_VIDEOTEXT = 31,
    DISPLAYABLE_SIDE_VIEW_CAMERA = 32,
    DISPLAYABLE_LAST_ELEMENT = 33
};

enum DisplayRequest {
    REQUEST_SET_POSITION = 4,
    REQUEST_GET_DIMENSION = 5,
    REQUEST_SWITCH_DISPLAY = 7,
    REQUEST_SET_BRIGHTNESS = 10,
    REQUEST_SET_CONTRAST = 11,
    REQUEST_SET_COLOR = 12,
    REQUEST_SET_TINT = 13,
    REQUEST_GET_BRIGHTNESS = 14,
    REQUEST_GET_CONTRAST = 15,
    REQUEST_GET_COLOR = 16,
    REQUEST_GET_TINT = 17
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

class CVideoManagementDevCtrlProxy {
public:
    void setBrightness(const unsigned char &source, const unsigned char &sink, signed char value) __asm__("FUN_0847e000");
    void setContrast(const unsigned char &source, const unsigned char &sink, signed char value) __asm__("FUN_0847e050");
    void setColor(const unsigned char &source, const unsigned char &sink, signed char value) __asm__("FUN_0847e0a0");
    void setTint(const unsigned char &source, const unsigned char &sink, signed char value) __asm__("FUN_0847e0f0");
};

class COnOffDevCtrlProxy;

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
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void responseBrightness(const int &id, const int &display, const int &value);
    virtual void responseContrast(const int &id, const int &display, const int &value);
    virtual void responseColor(const int &id, const int &display, const int &value);
    virtual void responseTint(const int &id, const int &display, const int &value);

    void requestFailed(DisplayRequest request) __asm__("FUN_085f4968");
};

class CDisplayManagementDevCtrlBase {
public:
    virtual ~CDisplayManagementDevCtrlBase();

private:
    int m_data[4];
};

class CDisplayManagementDevCtrl : public CDisplayManagementDevCtrlBase, public CSPHDisplayManagementCtrlStub {
public:
    virtual ~CDisplayManagementDevCtrl();

    int mapVideoSource(const int &cid) __asm__("FUN_085e6a98");
    int mapVideoSink(const int &display) __asm__("FUN_085e6b28");

    CDisplayable &getDisplayable(const int &id) __asm__("FUN_085e9048");
    CDisplay &getDisplay(const int &id) __asm__("FUN_085e84c0");
    CDisplayContext &getContext(const int &id) __asm__("FUN_085ea508");

    void requestSetPosition(const DisplayableID &id, const int &display, const int &x, const int &y) __asm__("FUN_085ea004");
    void requestGetDimension(const DisplayableID &id) __asm__("FUN_085e9e58");
    void requestSetBrightness(const DisplayableID &id, const int &display, const int &value) __asm__("FUN_085e9c90");
    void requestGetBrightness(const DisplayableID &id, const int &display) __asm__("FUN_085e9b04");
    void requestSetContrast(const DisplayableID &id, const int &display, const int &value) __asm__("FUN_085e993c");
    void requestGetContrast(const DisplayableID &id, const int &display) __asm__("FUN_085e97b0");
    void requestSetColor(const DisplayableID &id, const int &display, const int &value) __asm__("FUN_085e95e8");
    void requestGetColor(const DisplayableID &id, const int &display) __asm__("FUN_085e945c");
    void requestSetTint(const DisplayableID &id, const int &display, const int &value) __asm__("FUN_085e9294");
    void requestGetTint(const DisplayableID &id, const int &display) __asm__("FUN_085e9108");

private:
    int m_state[56];
    COnOffDevCtrlProxy *m_onOff;
    CVideoManagementDevCtrlProxy *m_videoManagement;
    int m_videoManagementAvailable;
    int m_260;
    CDisplayable m_invalidDisplayable;
    CDisplay m_invalidDisplay;
    CDisplayContext m_invalidContext;
    CDisplayableMap m_displayables;
    CDisplayMap m_displays;
    CDisplayContextMap m_contexts;
};

#endif
