#ifndef CHBLOGFUNCPROPUNCLASSIFIED_H
#define CHBLOGFUNCPROPUNCLASSIFIED_H

#include "CHBLogFuncBase.h"

class CHBLogFuncPropUnclassified : public CHBLogFuncProperty {
public:
    CHBLogFuncPropUnclassified(CHBLogFuncConfig *config);
    virtual int canCreateSETMessage();
    virtual int canCreateSETGETMessage();
    virtual int canCreateGETMessage();
    virtual int canCreateINCMessage();
    virtual int canCreateDECMessage();
    virtual void writeParams(CHBMessageStream *stream, CHBParameterList *parameters);
    virtual void readSTATUSMessage(CHBMessageStream *stream);

    int areValid(CHBParameterList *parameters) __asm__("FUN_08c5adcc");
    int send(unsigned opType) __asm__("FUN_08c5ae20");
};

#endif
