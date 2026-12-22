#ifndef CSPEECHSYNCSTATES_H
#define CSPEECHSYNCSTATES_H

#pragma interface

#include "CMostPropertyCtl.h"

class CSpeechConnectState : public CMostPropertyCtl {
public:
    CSpeechConnectState();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_source;
    CMostStringItem m_sink;
    CMostSource m_result;
};

class CSpeechDisconnectState : public CMostPropertyCtl {
public:
    CSpeechDisconnectState();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_source;
};

#endif
