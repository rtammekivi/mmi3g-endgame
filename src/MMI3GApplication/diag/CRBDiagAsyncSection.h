#ifndef CRBDIAGASYNCSECTION_H
#define CRBDIAGASYNCSECTION_H

#pragma interface

#include "CRBDiagBlock.h"

class CRBDiagAsyncSection {
public:
    enum { SectionCount = 4, NoSection = 0xff };

    virtual ~CRBDiagAsyncSection();

    CRBDiagExecInfo *getExecInfo(int section) __asm__("FUN_093ac994");
    void leave(unsigned section) __asm__("FUN_093ac9be");
    int remove(int section) __asm__("FUN_093aca1c");
    CRBDiagExecInfo *resume(int section) __asm__("FUN_093aca7e");
    void suspend(int section, unsigned char event) __asm__("FUN_093acac0");
    int continueEvent(CRBDiagExecInfo *execInfo, int output, CRBDiagBlock *block, CRBDiagValues *values)
        __asm__("FUN_093acaf4");
    int enter(CRBDiagExecInfo *execInfo, int event, int isAsync) __asm__("FUN_093acb3c");

protected:
    CRBDiagExecInfo *m_target;
    CRBDiagExecInfo *m_execInfos[SectionCount];
    unsigned char m_active;
    unsigned char m_events[SectionCount];
    unsigned char m_current;
    int m_isSynchronous;
};

#endif
