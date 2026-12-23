#ifndef CRBDIAGASYNCSECTION_H
#define CRBDIAGASYNCSECTION_H

#pragma interface

#include "CRBDiagBlock.h"

class CRBDiagAsyncSection {
public:
    CRBDiagAsyncSection(CRBDiagBlockFactory *factory);
    enum { SectionCount = 4, NoSection = 0xff };

    virtual ~CRBDiagAsyncSection();

    CRBDiagBlockFactory *factory() const { return m_factory; }
    int hasExecInfos() const { return m_execInfos != 0; }

    CRBDiagExecInfo *getExecInfo(int section) __asm__("FUN_093ac994");
    void leave(unsigned section) __asm__("FUN_093ac9be");
    int remove(int section) __asm__("FUN_093aca1c");
    CRBDiagExecInfo *resume(int section) __asm__("FUN_093aca7e");
    void suspend(int section, unsigned char event) __asm__("FUN_093acac0");
    int continueEvent(int output, CRBDiagExecInfo *execInfo, CDiagParameters *values, CRBDiagBlock *block)
        __asm__("FUN_093acaf4");
    int enter(CRBDiagExecInfo *execInfo, int event, int isSynchronous) __asm__("FUN_093acb3c");

protected:
    CRBDiagBlockFactory *m_factory;
    CRBDiagExecInfo *m_execInfos[SectionCount];
    unsigned char m_active;
    unsigned char m_events[SectionCount];
    unsigned char m_current;
    int m_isSynchronous;
};

#endif
