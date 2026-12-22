#ifndef CMOIPSPEECHCLIENT_H
#define CMOIPSPEECHCLIENT_H

#pragma interface

#include "CSDTPDevController.h"

class CMoipSpeechClient : public CHBObject, public CMoipDaemonStub {
public:
    CMoipSpeechClient();
    virtual ~CMoipSpeechClient();

private:
    short m_channel;
};

#endif
