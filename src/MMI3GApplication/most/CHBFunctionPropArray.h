#ifndef CHBFUNCTIONPROPARRAY_H
#define CHBFUNCTIONPROPARRAY_H

#pragma interface
#include "CHBFunctionPropSingle.h"

class CHBFunctionPropArray : public CHBFunctionProperty {
public:
    virtual int canCreateSTATUSMessage();
    virtual void writeParams(CHBMessageStream *stream, CHBParameterList *parameters);
    virtual void readSETMessage(CHBMessageStream *stream, int receiver);
    virtual void readSETGETMessage(CHBMessageStream *stream, int receiver);
    virtual void readGETMessage(CHBMessageStream *stream, int receiver);
    virtual void readINCMessage(CHBMessageStream *stream, int receiver);
    virtual void readDECMessage(CHBMessageStream *stream, int receiver);
    virtual int sendAutoStatusAt(int receiver, int single, unsigned char posX, unsigned char posY);

    void setSize(int size);
    void selectElements(CHBParameterList *parameters, CHBParameterMask *mask, int element);
    int send(int opType, int element);

    int m_maxSize;
    CHBParameterList m_236;
    CHBParameterList m_setGetParams;
    CHBParameterList m_setParams;
    CHBParameterList m_incParams;
    CHBParameterList m_decParams;
    int m_size;
    int m_emptySelected;
    unsigned char m_posX;
    unsigned char m_posY;
};

#endif
