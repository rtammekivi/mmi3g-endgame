#ifndef CHBDIAGCOMPONENT_H
#define CHBDIAGCOMPONENT_H

#pragma interface

#include "CRBDiagAsyncSection.h"
#include "CRBDiagBlock.h"

class CDiagComponentListener {
public:
    virtual ~CDiagComponentListener();
    virtual void sendResult(int output, CDiagParameters *values, int isAsync) = 0;
    virtual int enterSection(int event) = 0;
    virtual void leaveSection() = 0;
    virtual int isSectionActive() = 0;
    virtual void setReady() = 0;
    virtual void setBusy() = 0;
    virtual void setFailed() = 0;
};

class CDiagComponent {
public:
    enum { ResultDone, ResultPending };

    virtual ~CDiagComponent();
    virtual void unused2();
    virtual const char *getName() const;
    virtual int dispatch(int function, CDiagParameters *values, CDiagParameters **result);
};

class CDiagComponentFactory {
public:
    static CDiagComponentFactory *instance() __asm__("FUN_093aa3ec");
    virtual CDiagComponent *create(int component, int function, CDiagComponentListener *listener);
};

class CHBDiagComponent : public CRBDiagBlock, public CRBDiagAsyncSection, public CDiagComponentListener {
public:
    CHBDiagComponent(CRBDiagBlockFactory *factory, int component, int function, const char *name, const char *processor);
    virtual ~CHBDiagComponent();
    virtual const char *typeName() const;
    virtual int onDispatch(const CRBDiagInputRef &input, CDiagParameters **result);
    virtual void sendResult(int output, CDiagParameters *values, int isAsync);
    virtual int enterSection(int event);
    virtual void leaveSection();
    virtual int isSectionActive();
    virtual void setReady();
    virtual void setBusy();
    virtual void setFailed();

private:
    CDiagComponent *m_component;
    CRBDiagExecInfo *m_execInfo;
};

#endif
