#ifndef CTEMICMICROPHONESERVICEIMPL_H
#define CTEMICMICROPHONESERVICEIMPL_H

#pragma interface

#include "CMostServiceImpl.h"
#include "CtemicmicrophonemostdeviceCtrl.h"

class CMicrophoneWriter {
public:
    CMicrophoneWriter(const char *name);

private:
    char m_0[48];
};

class Ctemicmicrophoneserviceimpl : public CHBObject, public CHBMOSTDeviceStub {
public:
    Ctemicmicrophoneserviceimpl();
    virtual ~Ctemicmicrophoneserviceimpl();

private:
    CMostSession *m_session;
    CMicrophoneWriter *m_writer;
    CtemicmicrophoneserviceProxy *m_reader;
};

#endif
