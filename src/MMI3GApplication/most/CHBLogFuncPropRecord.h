#ifndef CHBLOGFUNCPROPRECORD_H
#define CHBLOGFUNCPROPRECORD_H

#pragma interface
#include "CHBLogFuncBase.h"

class CHBLogFuncPropRecord : public CHBLogFuncProperty {
public:
    CHBLogFuncPropRecord(CHBLogFuncConfig *config);
    virtual ~CHBLogFuncPropRecord();
    virtual int canCreateSETMessage();
    virtual int canCreateSETGETMessage();
    virtual int canCreateGETMessage();
    virtual int canCreateINCMessage();
    virtual int canCreateDECMessage();
    virtual void writeParams(CHBMessageStream *stream, CHBParameterList *parameters);
    virtual void readSTATUSMessage(CHBMessageStream *stream);

    void selectParams(CHBParameterList *parameters, CHBParameterMask *mask, int index) __asm__("FUN_08c5c684");
    int send(unsigned opType, int index) __asm__("FUN_08c5c738");

    unsigned char m_paramCount;
    unsigned char m_posX;
    unsigned char m_posY;
};

#endif
