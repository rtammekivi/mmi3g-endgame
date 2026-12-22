#ifndef CHBFUNCTIONPROPRECORD_H
#define CHBFUNCTIONPROPRECORD_H

#pragma interface
#include "CHBFunctionPropSingle.h"

class CHBFunctionPropRecord : public CHBFunctionProperty {
public:
    virtual int canCreateSTATUSMessage();
    virtual void writeParams(CHBMessageStream *stream, CHBParameterList *parameters);
    virtual void readSETMessage(CHBMessageStream *stream, int receiver);
    virtual void readSETGETMessage(CHBMessageStream *stream, int receiver);
    virtual void readGETMessage(CHBMessageStream *stream, int receiver);
    virtual void readINCMessage(CHBMessageStream *stream, int receiver);
    virtual void readDECMessage(CHBMessageStream *stream, int receiver);
    virtual int sendAutoStatusAt(int receiver, int single, unsigned char posX, unsigned char posY);

    unsigned char m_paramCount;
    CHBParameterList m_236;
    CHBParameterList m_setGetParams;
    CHBParameterList m_setParams;
    CHBParameterList m_incParams;
    CHBParameterList m_decParams;
    unsigned char m_posX;
    unsigned char m_posY;
};

#endif
