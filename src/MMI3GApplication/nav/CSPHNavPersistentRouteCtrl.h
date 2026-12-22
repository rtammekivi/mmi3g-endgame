#ifndef CSPHNAVPERSISTENTROUTECTRL_H
#define CSPHNAVPERSISTENTROUTECTRL_H

#pragma interface
#include "CNavCtrlEvent.h"

class CLocation;
class CRoute;
class CNavDeviceEvent;
class CSPHNavPersistentRouteCtrl;

class CNavDeviceCtrl {
public:
    static CNavDeviceCtrl *getInstance(const char *name) __asm__("FUN_08105b50");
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
    char m_0[2352];

public:
    CNavLanguageSettings m_language;
};

class CPersistentRouteData {
public:
    CPersistentRouteData(class CPersistentRouteFSM *fsm);
    virtual ~CPersistentRouteData();
    void start() __asm__("FUN_085a335c");

private:
    int m_4[61];

public:
    int m_isRouteEmpty;
    int m_isStoreAllowed;

private:
    int m_256[2];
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
    virtual void processEvent(const CNavDeviceEvent &event);
    virtual void processEvent(const CNavAppEvent &event) __asm__("FUN_08585ff0");
    virtual void processEvent(const CNavRouteMemoryEvent &event);
    int getNextIndexOfLocationWhichHasNoNavID(const CRoute &route, signed char &index, signed char start) __asm__("FUN_08586284");
    int findCountryTranslation(const CHBString &country, const CHBString &language, CHBString &translation) __asm__("FUN_08586720");
    void addCountryTranslation(const CHBString &abbreviation, const CHBString &country, const CHBString &language,
                               const CHBString &translation) __asm__("FUN_08587464");
    int getNextIndexOfLocationWhichHasNoCountryTranslated(const CRoute &route, signed char &index, signed char start) __asm__("FUN_08586828");

private:
    void updateEtcIsOperable();

    CNavDeviceCtrl *m_deviceCtrl;
    CNavAppCtrl *m_appCtrl;
    CNavRouteMemoryCtrl *m_routeMemoryCtrl;
    CRoutePresenter *m_presenter;
    CPersistentRouteFSM *m_fsm;
    CPersistentRouteData *m_data;
    int m_isRequestPending;
    int m_isEtcOperable;
    signed char m_translationIndex;
    signed char m_navIdIndex;
    CCountryTranslationList m_countries;
};

#endif
