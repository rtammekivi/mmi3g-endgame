#ifndef CHBLOGFUNCPROPARRAY_H
#define CHBLOGFUNCPROPARRAY_H

#pragma interface
#include "CHBLogFuncBase.h"

class CHBValueParameterList;

class CHBLogFuncPropArray : public CHBLogFuncProperty {
public:
    CHBLogFuncPropArray(CHBLogFuncConfig *config);
    virtual ~CHBLogFuncPropArray();
    virtual int canCreateSETMessage();
    virtual int canCreateSETGETMessage();
    virtual int canCreateGETMessage();
    virtual int canCreateINCMessage();
    virtual int canCreateDECMessage();
    virtual void writeParams(CHBMessageStream *stream, CHBParameterList *parameters);
    virtual void readSTATUSMessage(CHBMessageStream *stream);

    int setElement3c(CHBValueParameterList *parameters, int element, int value) __asm__("FUN_08c638fc");
    int setElement40(CHBValueParameterList *parameters, int element, int value) __asm__("FUN_08c639d8");
    void selectElements(CHBParameterList *parameters, CHBParameterMask *mask, int element) __asm__("FUN_08c63440");
    int send(unsigned opType, int element) __asm__("FUN_08c634ec");

    int m_maxSize;
    int m_size;
    int m_emptySelected;
    unsigned char m_posX;
    unsigned char m_posY;
};

#endif
