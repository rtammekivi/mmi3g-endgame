#ifndef CHBLOGFUNCPROPARRAYOFRECORD_H
#define CHBLOGFUNCPROPARRAYOFRECORD_H

#pragma interface
#include "CHBLogFuncBase.h"

class CHBValueParameterList;

class CHBLogFuncPropArrayOfRecord : public CHBLogFuncProperty {
public:
    CHBLogFuncPropArrayOfRecord(CHBLogFuncConfig *config);
    virtual ~CHBLogFuncPropArrayOfRecord();
    virtual int canCreateSETMessage();
    virtual int canCreateSETGETMessage();
    virtual int canCreateGETMessage();
    virtual int canCreateINCMessage();
    virtual int canCreateDECMessage();
    virtual void writeParams(CHBMessageStream *stream, CHBParameterList *parameters);
    virtual void readSTATUSMessage(CHBMessageStream *stream);
    virtual void createRecords(unsigned char count);

    int setRecord2c(CHBValueParameterList *parameters, int record, int value) __asm__("FUN_08c6228c");
    int setRecord3c(CHBValueParameterList *parameters, int record, int value) __asm__("FUN_08c62410");
    int setRecord44(CHBValueParameterList *parameters, int record, int value) __asm__("FUN_08c62534");
    int setRecord40(CHBValueParameterList *parameters, int record, int value) __asm__("FUN_08c62604");
    int setRecord64(CHBValueParameterList *parameters, int record, int value) __asm__("FUN_08c62680");
    unsigned char posXOf(int index) __asm__("FUN_08c60440");
    unsigned char posYOf(int index) __asm__("FUN_08c6047c");
    int recordStart(int index) __asm__("FUN_08c604a8");
    int isRecordSet(CHBParameterMask *mask, CHBParameterList *parameters, int start) __asm__("FUN_08c604d4");
    int areRequested(int count, CHBParameterList *parameters) __asm__("FUN_08c61200");
    void selectRecord(CHBParameterList *parameters, CHBParameterMask *mask, int record, int column)
        __asm__("FUN_08c61c78");
    void selectRecords(CHBParameterList *parameters, CHBParameterMask *mask, int record, int column)
        __asm__("FUN_08c61d44");
    int send(unsigned opType, int record, int column) __asm__("FUN_08c61de4");

    unsigned char m_maxRecords;
    unsigned char m_recordWidth;
    unsigned char m_recordCount;
    int m_dynamic;
    unsigned char m_posX;
    unsigned char m_posY;
    unsigned char m_size;
    int m_emptySelected;
};

#endif
