#ifndef CHBLOGFUNCPROPSINGLE_H
#define CHBLOGFUNCPROPSINGLE_H

#include "CHBLogFuncBase.h"

class CHBLogFuncPropSingle : public CHBLogFuncProperty {
public:
    CHBLogFuncPropSingle(CHBLogFuncConfig *config);
    virtual int canCreateSETMessage();
    virtual int canCreateSETGETMessage();
    virtual int canCreateGETMessage();
    virtual int canCreateINCMessage();
    virtual int canCreateDECMessage();
    virtual void writeParams(CHBMessageStream *stream, CHBParameterList *parameters);
    virtual void readSTATUSMessage(CHBMessageStream *stream);

    int areValid(CHBParameterList *parameters) __asm__("FUN_08c5b658");
    int send(unsigned opType) __asm__("FUN_08c5b6ac");
};

#endif
