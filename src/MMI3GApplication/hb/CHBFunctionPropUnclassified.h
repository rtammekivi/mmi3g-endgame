#ifndef CHBFUNCTIONPROPUNCLASSIFIED_H
#define CHBFUNCTIONPROPUNCLASSIFIED_H

#pragma interface
#include "CHBFunctionPropSingle.h"

class CHBFunctionPropUnclassified : public CHBFunctionProperty {
public:
    CHBFunctionPropUnclassified();
    virtual ~CHBFunctionPropUnclassified();
    virtual void readSETMessage(CHBMessageStream *stream, int receiver) __asm__("FUN_0809ee68");
    virtual void readSETGETMessage(CHBMessageStream *stream, int receiver) __asm__("FUN_0809f210");
    virtual void readGETMessage(CHBMessageStream *stream, int receiver) __asm__("FUN_0809f5b8");
    virtual void readINCMessage(CHBMessageStream *stream, int receiver) __asm__("FUN_0809f990");
    virtual void readDECMessage(CHBMessageStream *stream, int receiver) __asm__("FUN_0809fd38");

    int send(int opType) __asm__("FUN_0809eb84");
    int areValid(CHBParameterList *parameters) __asm__("FUN_0809eb30");

    CHBParameterList m_getParams;
    CHBParameterList m_setGetParams;
    CHBParameterList m_setParams;
    CHBParameterList m_incParams;
    CHBParameterList m_decParams;
};

#endif
