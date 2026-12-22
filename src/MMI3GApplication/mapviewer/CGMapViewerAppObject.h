#ifndef CGMAPVIEWERAPPOBJECT_H
#define CGMAPVIEWERAPPOBJECT_H

#pragma interface
#include "CHBList.h"

class CMapViewerView {
public:
    ~CMapViewerView();
};

class CMapViewerViewList {
public:
    ~CMapViewerViewList();
    int count() const { return m_count; }
    CMapViewerView *&operator[](int index) __asm__("FUN_0805f3e4");
    void remove(int first, int last) __asm__("FUN_080772e0");

private:
    int m_count;
    int m_4[3];
};

class CMapViewerAppStub {
public:
    CMapViewerAppStub();
    ~CMapViewerAppStub();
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
    int m_4[222];
};

class CMapViewerNavObserverProxy {
public:
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
    virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7();
    virtual void slot8(); virtual void slot9(); virtual void slot10(); virtual void slot11();
    virtual void slot12(); virtual void slot13(); virtual void slot14();

protected:
    int m_4[4];
};

class CMapViewerNavObserverListener {
public:
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
    virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7();
    virtual void slot8(); virtual void slot9(); virtual void slot10(); virtual void slot11();
    virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
    virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
    virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23();
    virtual void slot24(); virtual void slot25(); virtual void slot26(); virtual void slot27();
    virtual void slot28(); virtual void slot29(); virtual void slot30();

protected:
    int m_4[251];
};

class CMapViewerNavObserverObserver {
public:
    virtual void slot0(); virtual void slot1(); virtual void slot2();

protected:
    int m_4[3];
};

class CMapViewerNavObserverNotifier {
public:
    virtual void slot0(); virtual void slot1();

protected:
    int m_4[584];
};

class CMapViewerNavObserver : public CMapViewerNavObserverProxy, public CMapViewerNavObserverListener, public CMapViewerNavObserverObserver, public CMapViewerNavObserverNotifier {
public:
    CMapViewerNavObserver();
    ~CMapViewerNavObserver();
};

class CMapViewerFeatureListener {
public:
    CMapViewerFeatureListener();
    ~CMapViewerFeatureListener();
    virtual void slot0(); virtual void slot1(); virtual void slot2();

protected:
    int m_4[3];
};

class CMapViewerTimerListener {
public:
    CMapViewerTimerListener();
    ~CMapViewerTimerListener();
    virtual void slot0();

protected:
    int m_4[3];
};

class CMapViewerRestrictions {
public:
    CMapViewerRestrictions();
    ~CMapViewerRestrictions();

private:
    int m_0[11];
};

class CMapViewerRoute {
public:
    CMapViewerRoute();
    ~CMapViewerRoute();

private:
    int m_0[12];
};

class CMapViewerManoeuvre {
public:
    CMapViewerManoeuvre();
    ~CMapViewerManoeuvre();

private:
    int m_0[41];
};

class CMapViewerGuidance {
public:
    CMapViewerGuidance();
    ~CMapViewerGuidance();

private:
    int m_0[102];
};

class CMapViewerVisibilityList {
public:
    CMapViewerVisibilityList();
    ~CMapViewerVisibilityList();

private:
    int m_0[12];
};

class CMapViewerPoiCollector {
public:
    CMapViewerPoiCollector();
    ~CMapViewerPoiCollector();

private:
    int m_0[19];
};

class CMapViewerPositionCollector {
public:
    CMapViewerPositionCollector();
    ~CMapViewerPositionCollector();

private:
    int m_0[25];
};

class CMapViewerFeatureCtrl {
public:
    CMapViewerFeatureCtrl();
    ~CMapViewerFeatureCtrl();

private:
    int m_0[96];
};

class CMapViewerZoomLevels {
public:
    CMapViewerZoomLevels();
    ~CMapViewerZoomLevels();

private:
    int m_0[4];
};

class CMapViewerDestinations {
public:
    CMapViewerDestinations();
    ~CMapViewerDestinations();

private:
    int m_0[15];
};

class CMapViewerCommandQueue {
public:
    CMapViewerCommandQueue();
    ~CMapViewerCommandQueue();

private:
    int m_0[25];
};

class CHBTimerListener;

class CHBPeriodicTimer {
public:
    CHBPeriodicTimer(CHBTimerListener *listener);
    ~CHBPeriodicTimer();

private:
    int m_0[4];
};

class CMapViewerRouteStyles {
public:
    CMapViewerRouteStyles();
    ~CMapViewerRouteStyles();

private:
    int m_0[6];
};

class CMapViewerRouteCards {
public:
    CMapViewerRouteCards();
    ~CMapViewerRouteCards();

private:
    int m_0[20];
};

class CMapViewerRouteRanges {
public:
    CMapViewerRouteRanges();
    ~CMapViewerRouteRanges();

private:
    int m_0[21];
};

class CMapViewerFlags {
public:
    CMapViewerFlags();
    ~CMapViewerFlags();

private:
    int m_0[8];
};

class CMapViewerPosition {
public:
    CMapViewerPosition();
    ~CMapViewerPosition();

private:
    int m_0[6];
};

class CGMapViewerAppObject : public CMapViewerAppStub,
        public CMapViewerNavObserver,
        public CMapViewerFeatureListener,
        public CMapViewerTimerListener {
public:
    virtual ~CGMapViewerAppObject();

private:
    CMapViewerViewList * m_views;
    int m_4312[3];
    CMapViewerRestrictions m_restrictions;
    CMapViewerRoute m_route;
    CMapViewerManoeuvre m_manoeuvre;
    CMapViewerGuidance m_guidance;
    CMapViewerVisibilityList m_visibilities;
    int * m_routeState;
    int m_5040[1];
    CMapViewerPoiCollector m_poiCollector;
    CMapViewerPositionCollector m_positionCollector;
    int * m_trafficState;
    CMapViewerFeatureCtrl m_featureCtrl;
    CMapViewerZoomLevels m_zoomLevels;
    CMapViewerDestinations m_destinations;
    CMapViewerCommandQueue m_commands;
    CHBPeriodicTimer m_positionTimer;
    CHBPeriodicTimer m_viewTimer;
    CHBPeriodicTimer m_routeTimer;
    int m_5832[2];
    CMapViewerRouteStyles m_routeStyles;
    CMapViewerRouteCards m_routeCards;
    CMapViewerRouteRanges m_routeRanges;
    CMapViewerFlags m_flags;
    CMapViewerPosition m_position;
};

#endif
