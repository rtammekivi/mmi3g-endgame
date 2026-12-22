#ifndef CHBFUNCTIONPROPARRAYOFRECORD_H
#define CHBFUNCTIONPROPARRAYOFRECORD_H

#include "CHBFunctionPropSingle.h"

class CHBFunctionPropArrayOfRecord : public CHBFunctionProperty {
public:
    CHBFunctionPropArrayOfRecord();
    virtual ~CHBFunctionPropArrayOfRecord();
    virtual int sendAutoStatusAt(int receiver, int single, unsigned char posX, unsigned char posY);
    virtual void createRecords(unsigned char count);

    unsigned char m_maxRecords;
    unsigned char m_recordWidth;
    unsigned char m_recordCount;
    CHBParameterList m_setParams;
    CHBParameterList m_setGetParams;
    CHBParameterList m_getParams;
    CHBParameterList m_incParams;
    CHBParameterList m_decParams;
    unsigned char m_posX;
    unsigned char m_posY;
    unsigned char m_size;
    int m_emptySelected;
};

#endif
