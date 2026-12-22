#ifndef CHBSWDLJOBBASE_H
#define CHBSWDLJOBBASE_H

#include "CHBSWDLDataObject.h"

#pragma interface

class CHBSWDLJobBase {
public:
    CHBSWDLJobBase();
    CHBSWDLJobBase(CHBSWDLDataObject *dataObject);
    virtual ~CHBSWDLJobBase();
    virtual void execute();
    virtual int isThreadRunning();
    virtual void deactivate();
    void setInitialProgress(unsigned steps) __asm__("FUN_08f9e264");
    void progress(unsigned steps) __asm__("FUN_08f9e32c");
    void finish(int errorCode) __asm__("FUN_08f9e4c4");

    int m_state;
    int m_8;
    int m_12;
    unsigned m_steps;
    unsigned m_totalSteps;
    int m_errorCode;
    CHBSWDLDataObject *m_dataObject;
    int m_module;
};

#endif
