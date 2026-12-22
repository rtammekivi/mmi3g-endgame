#ifndef CSPHNAVPERSISTENTROUTECTRL_H
#define CSPHNAVPERSISTENTROUTECTRL_H

#pragma interface
#include "CNavCtrlEvent.h"

class CLocation;
class CRoute;
class CSPHNavPersistentRouteCtrl;

class CNavDeviceCtrl {
public:
    static CNavDeviceCtrl *getInstance(const char *name) __asm__("FUN_08105b50");

    char m_0[5136];
    int m_detailsStatus;
    char m_5140[300];
    CLocation m_details;
};

class CNavDeviceEvent {
    int m_0[6];

public:
    int m_result;
    unsigned m_id;
};

class CNavDeviceListener {
public:
    CNavDeviceListener();
    virtual ~CNavDeviceListener();
    virtual void processEvent(const CNavDeviceEvent &event);

private:
    int m_4[3];
};

class CNavLanguageSettings {
public:
    const CHBString &language() const __asm__("FUN_08585fd0");
};

class CRoutePresenter {
public:
    virtual void vf000(); virtual void vf004(); virtual void vf008(); virtual void vf00c();
    virtual void vf010(); virtual void vf014(); virtual void vf018(); virtual void vf01c();
    virtual void vf020(); virtual void vf024(); virtual void vf028(); virtual void vf02c();
    virtual void vf030(); virtual void vf034(); virtual void vf038(); virtual void vf03c();
    virtual void vf040(); virtual void vf044(); virtual void vf048(); virtual void vf04c();
    virtual void vf050(); virtual void vf054(); virtual void vf058(); virtual void vf05c();
    virtual void vf060(); virtual void vf064(); virtual void vf068(); virtual void vf06c();
    virtual void vf070(); virtual void vf074(); virtual void vf078(); virtual void vf07c();
    virtual void vf080(); virtual void vf084(); virtual void vf088(); virtual void vf08c();
    virtual void vf090(); virtual void vf094(); virtual void vf098(); virtual void vf09c();
    virtual void vf0a0();
    virtual void updateRmPersistentRoute(const CRouteDescription &route);

private:
    char m_4[2348];

public:
    CNavLanguageSettings m_language;
};

class CPersistentRouteData {
public:
    CPersistentRouteData(class CPersistentRouteFSM *fsm);
    virtual ~CPersistentRouteData();
    void start() __asm__("FUN_085a335c");
    void rmResultReceived() __asm__("FUN_085a3644");
    void rmMakeRoutePersistentCalledWithCountryInOtherLanguage() __asm__("FUN_085a3bfc");
    void rmMakeRoutePersistentCalledAllNavIDsAvailable() __asm__("FUN_085a3d18");
    void rmMakeRoutePersistentCalled() __asm__("FUN_085a3e34");
    void liGetDetailsResultReceived() __asm__("FUN_085a37a8");
    void leaveDummy() __asm__("FUN_085a3970");
    void noNavIDReceived() __asm__("FUN_085a3aa8");
    void setRoute(const CRoute &route) { m_route = route; }
    void setLocationWithoutNavID(const CLocation &location) { m_locationWithoutNavID = location; }
    void setLocationWithForeignCountry(const CLocation &location) { m_locationWithForeignCountry = location; }
    void setEveryNavIDAvailable(const int &isAvailable) { m_isEveryNavIDAvailable = isAvailable; }
    void setEveryCountryTranslated(const int &isTranslated) { m_isEveryCountryTranslated = isTranslated; }
    void setRouteIndex(const int &index) { m_routeIndex = index; }

private:
    int m_4[11];

public:
    CRoute m_route;
    CLocation m_locationWithoutNavID;
    CLocation m_locationWithForeignCountry;
    int m_isEveryNavIDAvailable;
    int m_isEveryCountryTranslated;
    int m_routeIndex;
    int m_makePersistentResult;
};

class CPersistentRouteFSM {
public:
    CPersistentRouteFSM(CSPHNavPersistentRouteCtrl *ctrl, CRoutePresenter *presenter);
    virtual ~CPersistentRouteFSM();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void setData(CPersistentRouteData *data);

private:
    int m_4[3];
};

struct CCountryTranslation {
    CCountryTranslation();
    ~CCountryTranslation();

    CHBString m_abbreviation;
    CHBString m_country;
    CHBString m_translation;
    CHBString m_language;
};

class CCountryTranslationList {
public:
    CCountryTranslationList();
    ~CCountryTranslationList();
    int count() const { return m_count; }
    CCountryTranslation &at(int index) __asm__("FUN_085866e8");
    CCountryTranslation &operator[](int index) __asm__("FUN_085866b0");
    void append(const CCountryTranslation &translation) __asm__("FUN_08587448");
    void remove(int first, int last) __asm__("FUN_085871ec");

private:
    int m_count;
    int m_4[4];
};

class CSPHNavPersistentRouteCtrl : public CNavDeviceListener, public CNavAppListener, public CNavRouteMemoryListener {
public:
    CSPHNavPersistentRouteCtrl(CRoutePresenter *presenter);
    virtual ~CSPHNavPersistentRouteCtrl();
    virtual void processEvent(const CNavDeviceEvent &event) __asm__("FUN_0858765c");
    virtual void processEvent(const CNavAppEvent &event) __asm__("FUN_08585ff0");
    virtual void processEvent(const CNavRouteMemoryEvent &event);
    void processEventRouteMemoryCtrl(const CNavRouteMemoryEvent &event) __asm__("FUN_08586db0");
    int getNextIndexOfLocationWhichHasNoNavID(const CRoute &route, signed char &index, signed char start) __asm__("FUN_08586284");
    void requestRmMakeRoutePersistent(const CRouteDescription &route) __asm__("FUN_085869ac");
    int getIndexOfLocationWhichHasNoNavID(const CRoute &route, signed char &index) __asm__("FUN_08586344");
    int getIndexOfLocationWhichHasNoCountryTranslated(const CRoute &route, signed char &index) __asm__("FUN_08586940");
    int findCountryTranslation(const CHBString &country, const CHBString &language, CHBString &translation) __asm__("FUN_08586720");
    void addCountryTranslation(const CHBString &abbreviation, const CHBString &country, const CHBString &language,
                               const CHBString &translation) __asm__("FUN_08587464");
    int getNextIndexOfLocationWhichHasNoCountryTranslated(const CRoute &route, signed char &index, signed char start) __asm__("FUN_08586828");

private:
    void updateEtcIsOperable();
    void updateRmIsOperable();

    CNavDeviceCtrl *m_deviceCtrl;
    CNavAppCtrl *m_appCtrl;
    CNavRouteMemoryCtrl *m_routeMemoryCtrl;
    CRoutePresenter *m_presenter;
    CPersistentRouteFSM *m_fsm;
    CPersistentRouteData *m_data;
    int m_isRequestPending;
    int m_isEtcOperable;
    signed char m_navIdIndex;
    signed char m_translationIndex;
    CCountryTranslationList m_countries;
};

#endif
