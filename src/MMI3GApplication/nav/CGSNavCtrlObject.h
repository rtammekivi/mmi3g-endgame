#ifndef CGSNAVCTRLOBJECT_H
#define CGSNAVCTRLOBJECT_H

#pragma interface

#include "CHBString.h"

class CGSNavDialogueContext;
class CGSNavCtrl;
typedef void (CGSNavCtrl::*GSNavCtrlCallback)();

class CNavLocation {
public:
    CNavLocation();
    ~CNavLocation();

private:
    int m_0[8];
};

class CGSNavPoiIdList {
public:
    CGSNavPoiIdList();
    ~CGSNavPoiIdList();

private:
    int m_0[5];
};

class CGSNavData {
public:
    CGSNavData();
    ~CGSNavData();

    int m_0[77];
    CNavLocation *m_destinationLocation;
    int m_312[12];
    CNavLocation *m_poiAttributeLocation;
    int m_364[6];
    CNavLocation *m_defaultLocation;
    int m_392[6];
};

class CGSNavStub {
public:
    CGSNavStub();
    virtual ~CGSNavStub();
    virtual void slot0();
    virtual void slot1();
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
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void slot40();
    virtual void slot41();
    virtual void slot42();
    virtual void slot43();
    virtual void slot44();
    virtual void slot45();
    virtual void slot46();
    virtual void slot47();
    virtual void slot48();
    virtual void slot49();

private:
    int m_4[46];
};

class CGSNavTimerListener {
public:
    virtual void onTimer(int state);
};

class CGSNavFirstStrategy {
public:
    CGSNavFirstStrategy();

private:
    int m_0[1];
};

class CGSNavTextStrategy {
public:
    CGSNavTextStrategy();
    ~CGSNavTextStrategy();

private:
    int m_0[1];
};

class CGSNavFileStrategy {
public:
    CGSNavFileStrategy();
    ~CGSNavFileStrategy();

private:
    int m_0[1];
};

class CGSNavIdStrategy {
public:
    CGSNavIdStrategy();
    ~CGSNavIdStrategy();

private:
    int m_0[1];
};

class CGSNavCategoryStrategy {
public:
    CGSNavCategoryStrategy();

private:
    int m_0[1];
};

class CGSNavBrandStrategy {
public:
    CGSNavBrandStrategy();

private:
    int m_0[1];
};

class CGSNavNameStrategy {
public:
    CGSNavNameStrategy();

private:
    int m_0[1];
};

class CGSNavVicinityStrategy {
public:
    CGSNavVicinityStrategy();

private:
    int m_0[1];
};

class CGSNavRouteStrategy {
public:
    CGSNavRouteStrategy();

private:
    int m_0[1];
};

class CGSNavDefaultStrategy {
public:
    CGSNavDefaultStrategy();

private:
    int m_0[1];
};

class CGSNavState {
public:
    explicit CGSNavState(CGSNavDialogueContext *context);
    ~CGSNavState();
    void setCallbacks(CGSNavCtrl *target, GSNavCtrlCallback onResult, int option, int token) __asm__("FUN_08db8bc4");

private:
    int m_0[9];
};

class CGSNavDestinationState {
public:
    explicit CGSNavDestinationState(CGSNavDialogueContext *context);
    ~CGSNavDestinationState();
    void setCallbacks(CGSNavCtrl *target, GSNavCtrlCallback onResult, int option, int token) __asm__("FUN_08db8be0");

private:
    int m_0[20];
};

class CGSNavFileState {
public:
    explicit CGSNavFileState(CGSNavDialogueContext *context);
    ~CGSNavFileState();
    void setCallbacks(CGSNavCtrl *target, GSNavCtrlCallback onResult, int option, int token) __asm__("FUN_08db8b70");

private:
    int m_0[20];
};

class CGSNavFileInfoState {
public:
    explicit CGSNavFileInfoState(CGSNavDialogueContext *context);
    ~CGSNavFileInfoState();
    void setCallbacks(CGSNavCtrl *target, GSNavCtrlCallback onResult, int option, int token) __asm__("FUN_08db8b8c");

private:
    int m_0[20];
};

class CGSNavFileStatusState {
public:
    explicit CGSNavFileStatusState(CGSNavDialogueContext *context);
    ~CGSNavFileStatusState();
    void setCallbacks(CGSNavCtrl *target, GSNavCtrlCallback onResult, int option, int token) __asm__("FUN_08db8ba8");

private:
    int m_0[20];
};

class CGSNavApplicationState {
public:
    explicit CGSNavApplicationState(CGSNavDialogueContext *context);
    ~CGSNavApplicationState();
    void setCallbacks(CGSNavCtrl *target, GSNavCtrlCallback onResult, int option, int token) __asm__("FUN_08db8bfc");

private:
    int m_0[34];
};

class CGSNavCtrl : public CGSNavData, public CGSNavStub, public CGSNavTimerListener {
public:
    explicit CGSNavCtrl(CGSNavDialogueContext *context);
    virtual ~CGSNavCtrl();

private:
    CGSNavFirstStrategy m_firstStrategy;
    CGSNavTextStrategy m_textStrategy;
    CGSNavFileStrategy m_fileStrategy;
    CGSNavIdStrategy m_idStrategy;
    CGSNavDialogueContext *m_context;
    CHBString m_query;
    CHBString m_lastDestinationsName;
    CHBString m_language;
    int m_statusType;
    CNavLocation m_poiLocation;
    CGSNavPoiIdList m_poiIds;
    void *m_statusCommand;
    void *m_poiStrategies[6];
    CGSNavCategoryStrategy m_categoryStrategy;
    CGSNavBrandStrategy m_brandStrategy;
    CGSNavNameStrategy m_nameStrategy;
    CGSNavVicinityStrategy m_vicinityStrategy;
    CGSNavRouteStrategy m_routeStrategy;
    CGSNavDefaultStrategy m_defaultStrategy;
    void *m_strategies[3];
    CGSNavState m_fileState;
    CGSNavState m_setDestinationState;
    CGSNavState m_checkLocationState;
    CGSNavState m_destinationIdState;
    CGSNavState m_getFileState;
    CGSNavState m_modeState;
    CGSNavState m_infoState;
    CGSNavState m_detailState;
    CGSNavState m_poiInfoState;
    CGSNavState m_clearLocationState;
    CGSNavDestinationState m_getDestinationState;
    CGSNavFileState m_lastDestinationsState;
    CGSNavFileState m_poiAttributeState;
    CGSNavFileState m_checkPoiAttributeState;
    CGSNavFileState m_clearPoiAttributeState;
    CGSNavFileInfoState m_fileInfoState;
    CGSNavFileStatusState m_fileStatusState;
    CGSNavApplicationState m_applicationState;
    GSNavCtrlCallback m_applicationCallback;
};

#endif
