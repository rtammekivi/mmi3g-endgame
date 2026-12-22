#ifndef CHBLOGFUNCMETHODTRIGGER_H
#define CHBLOGFUNCMETHODTRIGGER_H

#pragma interface
#include "CHBLogFuncMethod.h"

class CHBLogFuncMethodTrigger : public CHBLogFuncMethod {
public:
    CHBLogFuncMethodTrigger(CHBLogFuncConfig *config);
    virtual ~CHBLogFuncMethodTrigger();
    virtual int canCreateSTARTMessage();
    virtual int canCreateSTARTACKMessage(unsigned short senderHandle);
    virtual int canCreateSTARTRESULTMessage();
    virtual int canCreateSTARTRESULTACKMessage(unsigned short senderHandle);
    virtual int canCreateABORTMessage();
    virtual int canCreateABORTACKMessage(unsigned short senderHandle);
    virtual void writeParams(CHBMessageStream *stream, int opType);
    virtual void writeAckParams(unsigned short senderHandle, CHBMessageStream *stream, int opType);
    virtual void readRESULTMessage(CHBMessageStream *stream);
    virtual void readRESULTACKMessage(CHBMessageStream *stream);

};

#endif
