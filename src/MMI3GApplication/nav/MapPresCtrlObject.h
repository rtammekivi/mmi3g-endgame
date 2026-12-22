#ifndef MAPPRESCTRLOBJECT_H
#define MAPPRESCTRLOBJECT_H

#pragma interface
#include "CHBString.h"

class CMapPresenterInfoService {
public:
    static CMapPresenterInfoService *getInstance(const char *name) __asm__("FUN_09070588");
    void release() __asm__("FUN_090705b4");
};

class CMapPresenterMap2D {
public:
    static CMapPresenterMap2D *getInstance(const char *name) __asm__("FUN_08d2ad7c");
    void release() __asm__("FUN_08d2ae04");
};

int currentThread() __asm__("FUN_0807543c");
const char *const &threadName(const int &thread) __asm__("FUN_08074a88");

struct CMapPresenterArea {
    CMapPresenterArea();

    int m_x;
    int m_y;
    int m_width;
    int m_height;
};

struct CMapPresenterManoeuvre {
    CMapPresenterManoeuvre();

    int m_view;
    int m_index;
};

struct CDisplayInfo {
    int m_0[2];
    unsigned short m_width;
    unsigned short m_height;
    int m_12[8];
};

class CMapPresenterBase {
public:
    CMapPresenterBase();
    ~CMapPresenterBase();
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
    virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7();
    virtual void slot8(); virtual void slot9(); virtual void slot10(); virtual void slot11();
    virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
    virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
    virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23();
    virtual void slot24(); virtual void slot25(); virtual void slot26(); virtual void slot27();
    virtual void slot28(); virtual void slot29(); virtual void slot30(); virtual void slot31();
    virtual void slot32(); virtual void slot33(); virtual void slot34(); virtual void slot35();
    virtual void slot36(); virtual void slot37(); virtual void slot38(); virtual void slot39();
    virtual void slot40(); virtual void slot41(); virtual void slot42(); virtual void slot43();
    virtual void slot44(); virtual void slot45(); virtual void slot46(); virtual void slot47();
    virtual void slot48(); virtual void slot49(); virtual void slot50(); virtual void slot51();
    virtual void slot52(); virtual void slot53(); virtual void slot54(); virtual void slot55();
    virtual void slot56(); virtual void slot57(); virtual void slot58(); virtual void slot59();
    virtual void slot60(); virtual void slot61(); virtual void slot62(); virtual void slot63();
    virtual void slot64(); virtual void slot65(); virtual void slot66(); virtual void slot67();
    virtual void slot68(); virtual void slot69(); virtual void slot70(); virtual void slot71();
    virtual void slot72(); virtual void slot73(); virtual void slot74(); virtual void slot75();
    virtual void slot76(); virtual void slot77(); virtual void slot78(); virtual void slot79();
    virtual void slot80(); virtual void slot81(); virtual void slot82(); virtual void slot83();
    virtual void slot84(); virtual void slot85(); virtual void slot86(); virtual void slot87();
    virtual void slot88(); virtual void slot89(); virtual void slot90(); virtual void slot91();
    virtual void slot92(); virtual void slot93(); virtual void slot94(); virtual void slot95();
    virtual void slot96(); virtual void slot97(); virtual void slot98(); virtual void slot99();
    virtual void slot100(); virtual void slot101(); virtual void slot102();

protected:
    int m_4[158];
};

class CMapPresenterObject {
public:
    CMapPresenterObject();
    ~CMapPresenterObject();
    virtual void slot0(); virtual void slot1();

protected:
    int m_4[4];
};

class CMapPresenterAppClientProxy {
public:
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
    virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7();
    virtual void slot8(); virtual void slot9(); virtual void slot10(); virtual void slot11();
    virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
    virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
    virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23();
    virtual void slot24(); virtual void slot25(); virtual void slot26(); virtual void slot27();
    virtual void slot28(); virtual void slot29(); virtual void slot30(); virtual void slot31();
    virtual void slot32(); virtual void slot33(); virtual void slot34(); virtual void slot35();
    virtual void slot36(); virtual void slot37(); virtual void slot38(); virtual void slot39();
    virtual void slot40(); virtual void slot41(); virtual void slot42(); virtual void slot43();
    virtual void slot44(); virtual void slot45(); virtual void slot46(); virtual void slot47();
    virtual void slot48(); virtual void slot49(); virtual void slot50(); virtual void slot51();
    virtual void slot52(); virtual void slot53(); virtual void slot54(); virtual void slot55();
    virtual void slot56(); virtual void slot57(); virtual void slot58(); virtual void slot59();
    virtual void slot60(); virtual void slot61(); virtual void slot62(); virtual void slot63();
    virtual void slot64(); virtual void slot65(); virtual void slot66(); virtual void slot67();
    virtual void slot68(); virtual void slot69(); virtual void slot70(); virtual void slot71();
    virtual void slot72(); virtual void slot73(); virtual void slot74(); virtual void slot75();
    virtual void slot76(); virtual void slot77(); virtual void slot78(); virtual void slot79();
    virtual void slot80(); virtual void slot81(); virtual void slot82(); virtual void slot83();
    virtual void slot84(); virtual void slot85(); virtual void slot86(); virtual void slot87();
    virtual void slot88(); virtual void slot89(); virtual void slot90(); virtual void slot91();
    virtual void slot92(); virtual void slot93(); virtual void slot94(); virtual void slot95();
    virtual void slot96(); virtual void slot97(); virtual void slot98(); virtual void slot99();
    virtual void slot100(); virtual void slot101(); virtual void slot102(); virtual void slot103();
    virtual void slot104(); virtual void slot105(); virtual void slot106(); virtual void slot107();
    virtual void slot108(); virtual void slot109(); virtual void slot110(); virtual void slot111();
    virtual void slot112(); virtual void slot113();

protected:
    int m_4[3];
};

class CMapPresenterAppClientListener {
public:
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();

protected:
    int m_4[2];
};

class CMapPresenterAppClient : public CMapPresenterAppClientProxy, public CMapPresenterAppClientListener {
public:
    CMapPresenterAppClient(const char *name);
    void request(unsigned int id, int isStarted) __asm__("FUN_08dc941c");
    ~CMapPresenterAppClient();
};

class CMapPresenterInfoListener {
public:
    CMapPresenterInfoListener();
    ~CMapPresenterInfoListener();
    virtual void slot0(); virtual void slot1(); virtual void slot2();

protected:
    int m_4[3];
};

class CMapPresenterMapListener {
public:
    CMapPresenterMapListener();
    ~CMapPresenterMapListener();
    virtual void slot0(); virtual void slot1(); virtual void slot2();

protected:
    int m_4[3];
};

class CMapPresenterTimerListener {
public:
    CMapPresenterTimerListener();
    ~CMapPresenterTimerListener();
    virtual void slot0(); virtual void slot1(); virtual void slot2();

protected:
    int m_4[3];
};

class CMapPresenterLocationsListener {
public:
    CMapPresenterLocationsListener();
    ~CMapPresenterLocationsListener();
    virtual void slot0();

protected:
    int m_4[3];
};

class CMapPresenterRouteBrowser {
public:
    CMapPresenterRouteBrowser(CMapPresenterLocationsListener *listener);
    ~CMapPresenterRouteBrowser();

private:
    int m_0[15];
};

class CMapPresenterLocations {
public:
    CMapPresenterLocations(CMapPresenterLocationsListener *listener);
    ~CMapPresenterLocations();

private:
    int m_0[120];
};

class CMapPresenterTimeSettingsBase {
public:
    CMapPresenterTimeSettingsBase(CMapPresenterLocationsListener *listener, const CHBString &name);
    ~CMapPresenterTimeSettingsBase();
    void setWideScreen(int isWideScreen) { m_isWideScreen = isWideScreen; }

private:
    int m_0[116];
    int m_isWideScreen;
    int m_468;
};

class CMapPresenterTimeSettings : public CMapPresenterTimeSettingsBase {
public:
    CMapPresenterTimeSettings(CMapPresenterLocationsListener *listener, const CHBString &name)
        : CMapPresenterTimeSettingsBase(listener, name)
    {
    }
};

class CHBPeriodicTimer {
public:
    CHBPeriodicTimer(CMapPresenterTimerListener *listener);
    ~CHBPeriodicTimer();

private:
    int m_0[4];
};

class CMapPresenterFreezeList {
public:
    CMapPresenterFreezeList(int capacity);
    ~CMapPresenterFreezeList();

private:
    int m_0[5];
};

class MapPresCtrlObject : public CMapPresenterBase,
        public CMapPresenterObject,
        public CMapPresenterAppClient,
        public CMapPresenterInfoListener,
        public CMapPresenterMapListener,
        public CMapPresenterTimerListener,
        public CMapPresenterLocationsListener {
public:
    MapPresCtrlObject();
    virtual ~MapPresCtrlObject();

private:
    CMapPresenterInfoService * m_infoService;
    CMapPresenterMap2D * m_map2D;
    CMapPresenterRouteBrowser m_browser;
    CMapPresenterLocations m_locations;
    CMapPresenterTimeSettings m_timeSettings;
    int m_viewIndices[6];
    CMapPresenterArea m_viewPort;
    CHBPeriodicTimer m_scrollTimer;
    CHBPeriodicTimer m_positionTimer;
    int m_rotationState;
    CHBPeriodicTimer m_rotationTimer;
    short m_rotation;
    short m_1862;
    unsigned short m_locationIndex;
    short m_1866;
    int m_locationView;
    unsigned short m_scrollDirection;
    short m_scrollTicks;
    CMapPresenterManoeuvre m_manoeuvre;
    CMapPresenterManoeuvre m_offeredManoeuvre;
    CMapPresenterArea m_screen;
    int m_mode;
    int m_isEdgeBrowser;
    int m_routeCount;
    int m_routeIndex;
    int m_activeRoute;
    int m_hasDestinationFlags;
    CMapPresenterFreezeList m_viewFreeze;
};

#endif
