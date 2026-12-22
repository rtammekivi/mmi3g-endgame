#ifndef CASWDLPROGRESSCOMPONENTEVENT_H
#define CASWDLPROGRESSCOMPONENTEVENT_H

#pragma interface

#include "CHBList.h"
#include "CHBString.h"

class CASWDLProgressComponentEvent {
public:
    CASWDLProgressComponentEvent(int kind, const CHBList<CHBString> *arguments, int state, const CHBString &device,
                                 const CHBString &module, int instance, int progress);
    virtual ~CASWDLProgressComponentEvent();

private:
    int m_kind;
    int m_state;
    CHBString m_device;
    CHBString m_module;
    int m_instance;
    int m_progress;
    CHBList<CHBString> m_arguments;
};

#endif
