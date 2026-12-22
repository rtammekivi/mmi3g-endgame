#ifndef CSPHNAVIMPORTEXPORTCTRL_H
#define CSPHNAVIMPORTEXPORTCTRL_H

#pragma interface
#include "CNavCtrlEvent.h"

class CSPHNavImportExportCtrl;
class CImportExportPresenter;

class CImportExportData {
public:
    CImportExportData(class CImportExportFSM *fsm);
    void start() __asm__("FUN_085a2d04");
    void finished() __asm__("FUN_085a2460");

private:
    int m_0[33];

public:
    int m_isSuccessful;
    CNavDestinationList m_destinations;
    CNavRouteList m_importedRoutes;
    CNavRouteList m_routes;
};

class CImportExportFSM {
public:
    CImportExportFSM(CSPHNavImportExportCtrl *ctrl, CImportExportPresenter *presenter);
    virtual ~CImportExportFSM();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void setData(CImportExportData *data);

private:
    int m_4[4];
};

class CSPHNavImportExportCtrl : public CNavAppListener, public CNavRouteMemoryListener {
public:
    CSPHNavImportExportCtrl(CImportExportPresenter *presenter);
    virtual ~CSPHNavImportExportCtrl();
    virtual void processEvent(const CNavAppEvent &event) __asm__("FUN_085881ac");
    virtual void vf0c();
    virtual void vf10();
    virtual void processEvent(const CNavRouteMemoryEvent &event) __asm__("FUN_08588460");

private:
    CNavAppCtrl *m_appCtrl;
    CNavRouteMemoryCtrl *m_routeMemoryCtrl;
    CNavRouteMemoryCtrl *m_persistentRouteCtrl;
    CImportExportPresenter *m_presenter;
    CImportExportFSM *m_fsm;
    CImportExportData *m_data;
};

#endif
