#ifndef CHBFUNCTIONPROPARRAYOFRECORD_H
#define CHBFUNCTIONPROPARRAYOFRECORD_H

#pragma interface
#include "CHBFunctionPropSingle.h"

class CHBFunctionPropArrayOfRecord : public CHBFunctionProperty {
public:
    CHBFunctionPropArrayOfRecord();
    virtual ~CHBFunctionPropArrayOfRecord();
    virtual int canCreateSTATUSMessage();
    virtual void writeParams(CHBMessageStream *stream, CHBParameterList *parameters);
    virtual void readSETMessage(CHBMessageStream *stream, int receiver);
    virtual void readSETGETMessage(CHBMessageStream *stream, int receiver);
    virtual void readGETMessage(CHBMessageStream *stream, int receiver) __asm__("FUN_080a8858");
    virtual void readINCMessage(CHBMessageStream *stream, int receiver) __asm__("FUN_080a8ca8");
    virtual void readDECMessage(CHBMessageStream *stream, int receiver) __asm__("FUN_080a8e74");
    virtual int sendAutoStatusAt(int receiver, int single, unsigned char posX, unsigned char posY);
    virtual void resize(unsigned char size);

    unsigned char positionX(int index) __asm__("FUN_080a81f4");
    unsigned char positionY(int index) __asm__("FUN_080a8230");
    int firstOfRecord(int index) __asm__("FUN_080a825c");
    int isSelected(CHBParameterMask *mask, CHBParameterList *parameters, int first) __asm__("FUN_080a8288");
    int send(int opType, int record, int column) __asm__("FUN_080ab100");
    void setSize(int size) __asm__("FUN_080a905e");
    int areRequested(int count, CHBParameterList *parameters) __asm__("FUN_080a90bc");
    void selectRecord(CHBParameterList *parameters, CHBParameterMask *mask, int record, int column) __asm__("FUN_080aaf94");
    void selectRecords(CHBParameterList *parameters, CHBParameterMask *mask, int record, int column) __asm__("FUN_080ab060");

    unsigned char m_maxSize;
    unsigned char m_recordSize;
    unsigned char m_234;
    CHBParameterList m_236;
    CHBParameterList m_256;
    CHBParameterList m_276;
    CHBParameterList m_296;
    CHBParameterList m_316;
    unsigned char m_posX;
    unsigned char m_posY;
    unsigned char m_size;
    int m_sizeSet;
};

#endif
