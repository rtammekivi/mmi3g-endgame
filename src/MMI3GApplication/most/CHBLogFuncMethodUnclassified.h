#ifndef CHBLOGFUNCMETHODUNCLASSIFIED_H
#define CHBLOGFUNCMETHODUNCLASSIFIED_H

#pragma interface
#include "CHBLogFuncMethod.h"

class CHBLogFuncMethodUnclassified : public CHBLogFuncMethod {
public:
    CHBLogFuncMethodUnclassified(CHBLogFuncConfig *config);
    virtual ~CHBLogFuncMethodUnclassified();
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

    using CHBLogFuncMethod::sendAck;
    int areValid(CHBParameterList *parameters) __asm__("FUN_08c65720");
    int send(int opType) __asm__("FUN_08c65774");
    CHBParameter *parameter(unsigned short senderHandle, int index, int opType, CHBMethodSession **session)
        __asm__("FUN_08c65998");
    int sendAck(unsigned short senderHandle, int opType) __asm__("FUN_08c65c28");
};

#endif
