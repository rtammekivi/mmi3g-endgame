#ifndef CSPHNAVPRESCTRLOBJECT_H
#define CSPHNAVPRESCTRLOBJECT_H

#pragma interface
#include "CHBString.h"
#include "CNavStringList.h"

class CNavPresenterService {
public:
    virtual void slot0();
    virtual void destroy();
};

class CNavPresenterJobs {
public:
    ~CNavPresenterJobs();
    void stop() __asm__("FUN_08c779f8");
    int join() __asm__("FUN_08c7795c");
};

class CNavPresenterStub {
public:
    CNavPresenterStub();
    ~CNavPresenterStub();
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
    virtual void slot112(); virtual void slot113(); virtual void slot114(); virtual void slot115();
    virtual void slot116(); virtual void slot117(); virtual void slot118(); virtual void slot119();
    virtual void slot120(); virtual void slot121(); virtual void slot122(); virtual void slot123();
    virtual void slot124(); virtual void slot125(); virtual void slot126(); virtual void slot127();
    virtual void slot128(); virtual void slot129(); virtual void slot130(); virtual void slot131();
    virtual void slot132(); virtual void slot133(); virtual void slot134(); virtual void slot135();
    virtual void slot136(); virtual void slot137(); virtual void slot138(); virtual void slot139();
    virtual void slot140(); virtual void slot141(); virtual void slot142(); virtual void slot143();
    virtual void slot144(); virtual void slot145(); virtual void slot146(); virtual void slot147();
    virtual void slot148(); virtual void slot149(); virtual void slot150(); virtual void slot151();
    virtual void slot152(); virtual void slot153(); virtual void slot154(); virtual void slot155();
    virtual void slot156(); virtual void slot157(); virtual void slot158(); virtual void slot159();
    virtual void slot160(); virtual void slot161(); virtual void slot162(); virtual void slot163();
    virtual void slot164(); virtual void slot165(); virtual void slot166(); virtual void slot167();
    virtual void slot168(); virtual void slot169(); virtual void slot170(); virtual void slot171();
    virtual void slot172(); virtual void slot173(); virtual void slot174(); virtual void slot175();
    virtual void slot176(); virtual void slot177(); virtual void slot178(); virtual void slot179();
    virtual void slot180(); virtual void slot181(); virtual void slot182(); virtual void slot183();
    virtual void slot184(); virtual void slot185(); virtual void slot186(); virtual void slot187();
    virtual void slot188(); virtual void slot189(); virtual void slot190(); virtual void slot191();
    virtual void slot192(); virtual void slot193(); virtual void slot194(); virtual void slot195();
    virtual void slot196(); virtual void slot197(); virtual void slot198(); virtual void slot199();
    virtual void slot200(); virtual void slot201(); virtual void slot202(); virtual void slot203();
    virtual void slot204(); virtual void slot205();

protected:
    int m_4[469];
};

class CNavPresenterObject {
public:
    CNavPresenterObject();
    ~CNavPresenterObject();
    virtual void slot0(); virtual void slot1();

protected:
    int m_4[4];
};

class CNavPresenterAppListener {
public:
    CNavPresenterAppListener();
    ~CNavPresenterAppListener();
    virtual void slot0(); virtual void slot1(); virtual void slot2();

protected:
    int m_4[3];
};

class CNavPresenterDeviceListener {
public:
    CNavPresenterDeviceListener();
    ~CNavPresenterDeviceListener();
    virtual void slot0(); virtual void slot1(); virtual void slot2();

protected:
    int m_4[3];
};

class CNavPresenterPersistence {
public:
    CNavPresenterPersistence();
    ~CNavPresenterPersistence();
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
    virtual void slot4(); virtual void slot5(); virtual void slot6();

protected:
    int m_4[26];
};

class CNavPresenterMapInfo {
public:
    CNavPresenterMapInfo();
    ~CNavPresenterMapInfo();
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
    virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7();
    virtual void slot8(); virtual void slot9(); virtual void slot10();

protected:
    int m_4[28];
};

class CNavPresenterTimerListener {
public:
    CNavPresenterTimerListener();
    ~CNavPresenterTimerListener();
    virtual void slot0(); virtual void slot1(); virtual void slot2();

protected:
    int m_4[3];
};

class CNavPresenterRecorderListener {
public:
    CNavPresenterRecorderListener();
    ~CNavPresenterRecorderListener();
    virtual void slot0(); virtual void slot1(); virtual void slot2();

protected:
    int m_4[3];
};

class CNavPresenterErrorMemoryProxy {
public:
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
    virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7();
    virtual void slot8();

protected:
    int m_4[3];

public:
    void unregisterTrigger(const CHBString &name) __asm__("FUN_0856f7fc");
};

class CNavPresenterErrorMemoryListener {
public:
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();

protected:
    int m_4[2];
};

class CNavPresenterErrorMemory : public CNavPresenterErrorMemoryProxy, public CNavPresenterErrorMemoryListener {
public:
    CNavPresenterErrorMemory();
    ~CNavPresenterErrorMemory();
};

class CNavPresenterDiagnosis {
public:
    CNavPresenterDiagnosis();
    ~CNavPresenterDiagnosis();
    virtual void slot0();

protected:
    int m_4[33];
};

class CNavPresenterLanguage {
public:
    CNavPresenterLanguage();
    ~CNavPresenterLanguage();

private:
    int m_0[49];
};

class CNavPresenterCatalog {
public:
    CNavPresenterCatalog();
    ~CNavPresenterCatalog();

private:
    int m_0[35];
};

class CNavPresenterSDSCtrl {
public:
    CNavPresenterSDSCtrl();
    ~CNavPresenterSDSCtrl();

private:
    int m_0[59];
};

class CNavPresenterTraceCtrl {
public:
    CNavPresenterTraceCtrl();
    ~CNavPresenterTraceCtrl();

private:
    int m_0[16];
};

class CNavPresenterPoiCtrl {
public:
    CNavPresenterPoiCtrl();
    ~CNavPresenterPoiCtrl();

private:
    int m_0[46];
};

class CNavPresenterSOCtrl {
public:
    CNavPresenterSOCtrl();
    ~CNavPresenterSOCtrl();

private:
    int m_0[67];
};

class CNavPresenterRouteInfoCtrl {
public:
    CNavPresenterRouteInfoCtrl();
    ~CNavPresenterRouteInfoCtrl();

private:
    int m_0[13];
};

class CNavPresenterMessageCtrl {
public:
    CNavPresenterMessageCtrl();
    ~CNavPresenterMessageCtrl();

private:
    int m_0[10];
};

class CNavPresenterImportExportCtrl {
public:
    CNavPresenterImportExportCtrl();
    ~CNavPresenterImportExportCtrl();

private:
    int m_0[14];
};

class CNavPresenterPersistentRouteCtrl {
public:
    CNavPresenterPersistentRouteCtrl();
    ~CNavPresenterPersistentRouteCtrl();

private:
    int m_0[28];
};

class CNavPresenterRoute {
public:
    CNavPresenterRoute();
    ~CNavPresenterRoute();

private:
    int m_0[95];
};

class CNavPresenterLocation {
public:
    CNavPresenterLocation();
    ~CNavPresenterLocation();

private:
    int m_0[35];
};

class CNavPresenterDetails {
public:
    CNavPresenterDetails();
    ~CNavPresenterDetails();

private:
    int m_0[26];
};

class CNavPresenterDestination {
public:
    CNavPresenterDestination();
    ~CNavPresenterDestination();

private:
    int m_0[23];
};

class CHBTimerListener;

class CHBPeriodicTimer {
public:
    CHBPeriodicTimer(CHBTimerListener *listener);
    ~CHBPeriodicTimer();

private:
    int m_0[4];
};

class CNavPresenterPosition {
public:
    CNavPresenterPosition();
    ~CNavPresenterPosition();

private:
    int m_0[11];
};

class CNavPresenterUpdateCtrl {
public:
    CNavPresenterUpdateCtrl();
    ~CNavPresenterUpdateCtrl();

private:
    int m_0[281];
};

class CNavPresenterTrafficCtrl {
public:
    CNavPresenterTrafficCtrl();
    ~CNavPresenterTrafficCtrl();

private:
    int m_0[51];
};

class CSPHNavPresCtrlObject : public CNavPresenterStub,
        public CNavPresenterObject,
        public CNavPresenterAppListener,
        public CNavPresenterDeviceListener,
        public CNavPresenterPersistence,
        public CNavPresenterMapInfo,
        public CNavPresenterTimerListener,
        public CNavPresenterRecorderListener,
        public CNavPresenterErrorMemory,
        public CNavPresenterDiagnosis {
public:
    virtual ~CSPHNavPresCtrlObject();

private:
    CNavPresenterLanguage m_language;
    CNavPresenterCatalog m_catalog;
    CHBString m_country;
    int m_2692[2];
    CHBString m_region;
    CNavPresenterService * m_mapService;
    CNavPresenterService * m_routeService;
    CNavPresenterSDSCtrl m_sdsCtrl;
    CNavPresenterTraceCtrl m_traceCtrl;
    CNavPresenterPoiCtrl m_poiCtrl;
    CNavPresenterSOCtrl m_soCtrl;
    CNavPresenterRouteInfoCtrl m_routeInfoCtrl;
    CNavPresenterMessageCtrl m_messageCtrl;
    CNavPresenterImportExportCtrl m_importExportCtrl;
    CNavPresenterPersistentRouteCtrl m_persistentRouteCtrl;
    CNavPresenterRoute m_route;
    CNavPresenterRoute m_savedRoute;
    int m_4484[5];
    CNavPresenterLocation m_location;
    CNavPresenterDetails m_details;
    CNavPresenterDestination m_destination;
    CHBPeriodicTimer m_routeTimer;
    CHBPeriodicTimer m_positionTimer;
    CNavPresenterPosition m_position;
    CNavPresenterJobs * m_jobs;
    int m_4920[2];
    CNavPresenterUpdateCtrl m_updateCtrl;
    CHBString m_version;
    int m_6056[1];
    CNavPresenterTrafficCtrl m_trafficCtrl;
    CNavStringList m_mediaPaths;
    CHBPeriodicTimer m_updateTimer;
};

#endif
