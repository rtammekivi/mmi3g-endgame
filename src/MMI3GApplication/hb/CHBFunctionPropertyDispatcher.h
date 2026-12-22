#ifndef CHBFUNCTIONPROPERTYDISPATCHER_H
#define CHBFUNCTIONPROPERTYDISPATCHER_H

#pragma interface
#include "CHBFunctionPropSingle.h"

class CHBFunctionRequestHandler {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40(unsigned long long session);
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual int onSet(int functionId, CHBMessageStream *stream);
    virtual int onSetGet(int functionId, CHBMessageStream *stream);

    int onGet(int functionId, CHBMessageStream *stream) __asm__("FUN_080981d0");
};

class CHBFunctionPropertyDispatcher : public CHBFunctionProperty {
public:
    virtual int canCreateSTATUSMessage();
    virtual void vf4c();
    virtual void writeParams(CHBMessageStream *stream, CHBParameterList *parameters);
    virtual void readSETMessage(CHBMessageStream *stream, int receiver);
    virtual void readSETGETMessage(CHBMessageStream *stream, int receiver);
    virtual void readGETMessage(CHBMessageStream *stream, int receiver);
    virtual void readINCMessage(CHBMessageStream *stream, int receiver);
    virtual void readDECMessage(CHBMessageStream *stream, int receiver);

    int m_232[25];
    CHBFunctionRequestHandler *m_handler;
};

#endif
