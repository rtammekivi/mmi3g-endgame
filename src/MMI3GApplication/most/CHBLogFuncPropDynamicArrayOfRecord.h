#ifndef CHBLOGFUNCPROPDYNAMICARRAYOFRECORD_H
#define CHBLOGFUNCPROPDYNAMICARRAYOFRECORD_H

#pragma interface
#include "CHBLogFuncBase.h"

class CHBParaUShort;

class CHBParameterArray {
public:
    CHBParameterArray();
    CHBParameterArray(int size);
    CHBParameterArray(const CHBParameterArray &other);
    ~CHBParameterArray();
    CHBParameterArray &operator=(const CHBParameterArray &other) __asm__("FUN_080a2778");
    CHBParameter *&operator[](int index) __asm__("FUN_08099458");
    int count() const { return m_count; }
    int indexOf(CHBParameter *const &parameter) const __asm__("FUN_080a172c");
    void remove(int first, int last) __asm__("FUN_080a7688");
    void remove(CHBParameter *const &parameter) __asm__("FUN_080a773c");
    int append(CHBParameter *const &parameter) __asm__("FUN_080996e0");

    int m_count;
    int m_pad4[3];
};

class CHBParameterRecord {
public:
    CHBParameterRecord();
    CHBParameterRecord(const CHBParameterRecord &other);
    CHBParameterRecord(const unsigned short &tag, const CHBParameterArray &parameters);
    ~CHBParameterRecord();
    CHBParameterRecord &operator=(const CHBParameterRecord &other) __asm__("FUN_080a27b8");
    CHBParameterArray parameters() const { return m_parameters; }

    unsigned short m_tag;
    CHBParameterArray m_parameters;
};

class CHBParameterRecords {
public:
    CHBParameterRecords();
    ~CHBParameterRecords();
    int count() const { return m_count; }
    const CHBParameterRecord &operator[](int index) const __asm__("FUN_08099420");
    CHBParameterRecord &at(int index) __asm__("FUN_080a1868");
    int indexOf(const CHBParameterRecord &record) const __asm__("FUN_080a197c");
    void remove(const CHBParameterRecord &record) __asm__("FUN_080a7964");
    void clear() __asm__("FUN_080a291c");
    void insert(int index, int count, const CHBParameterRecord &record) __asm__("FUN_080a48e8");

    int m_count;
    int m_pad4[7];
};

struct CHBSelectedParameter {
    CHBSelectedParameter(const CHBSelectedParameter &other);

    CHBParameter *m_parameter;
    unsigned short m_tag;
};

class CHBSelectedParameters {
public:
    CHBSelectedParameters();
    CHBSelectedParameters(const CHBSelectedParameters &other);
    ~CHBSelectedParameters();
    int count() const { return m_count; }
    CHBSelectedParameter &at(int index) __asm__("FUN_080a2530");
    CHBParameter *parameter(int index) { return at(index).m_parameter; }
    int indexOf(CHBParameter *const &parameter) const __asm__("FUN_080a5078");
    void clear() __asm__("FUN_080a546c");
    int insert(CHBParameter *const &parameter, const unsigned short &tag) __asm__("FUN_08099ab8");

    int m_count;
    int m_pad4[6];
};

class CHBLogFuncPropDynamicArrayOfRecord : public CHBLogFuncProperty {
public:
    CHBLogFuncPropDynamicArrayOfRecord(CHBLogFuncConfig *config);
    virtual ~CHBLogFuncPropDynamicArrayOfRecord();
    virtual void readERRORMessage(CHBMessageStream *stream);
    virtual int sendAvailableMessage();
    virtual void sendError(int opType, unsigned char code, CHBMessageStream info);
    virtual void sendErrorByte(int opType, unsigned char code, unsigned char info);
    virtual int canCreateSETMessage();
    virtual int canCreateSETGETMessage();
    virtual int canCreateGETMessage();
    virtual void readSTATUSMessage(CHBMessageStream *stream);
    virtual int recordCount();
    virtual int beginInsert(int index, unsigned short tag);
    virtual void writeSelection(CHBMessageStream *stream);
    virtual void readInserted(unsigned short previousTag, CHBMessageStream stream);
    virtual void removeRecord(unsigned short tag);
    virtual CHBParameterArray createParameters(unsigned short tag) = 0;
    virtual void clear();
    virtual void insertRecord(CHBParameterArray parameters, int index);

    int readTag(CHBMessageStream *stream, unsigned short &tag) __asm__("FUN_08c5d9b6");
    void sendTaggedErrorByte(int opType, unsigned short functionId, unsigned char code, unsigned char info)
        __asm__("FUN_08c5da00");
    void sendTaggedError(int opType, unsigned short functionId, unsigned char code, CHBMessageStream info)
        __asm__("FUN_08c5dac4");
    unsigned short tagAt(int index) __asm__("FUN_08c5dd90");
    CHBParameter *parameterAt(int index, int position) __asm__("FUN_08c5dddc");
    int indexOfTag(unsigned short tag) __asm__("FUN_08c5de5c");
    int indexOf(unsigned short tag) __asm__("FUN_08c5e154");
    unsigned char positionOf(unsigned short tag, CHBParameter *parameter) __asm__("FUN_08c5decc");
    void writeRecords(CHBMessageStream *stream, unsigned short tag, int position) __asm__("FUN_08c5df48");
    CHBParameter *parameter(unsigned short tag, int position) __asm__("FUN_08c5e1f0");
    void releaseParameters(CHBParameterArray parameters) __asm__("FUN_08c5e488");
    void deleteParameters(CHBParameterArray parameters) __asm__("FUN_08c5e4e0");
    void createEndRecord() __asm__("FUN_08c5f154");
    int isComplete(unsigned short tag, CHBSelectedParameters selected) __asm__("FUN_08c5f558");

    unsigned char m_424;
    unsigned char m_recordWidth;
    CHBParameterRecords m_records;
    CHBSelectedParameters m_setSelection;
    CHBSelectedParameters m_getSelection;
    unsigned short m_insertedTag;
    unsigned short m_insertedIndex;
    int m_inserting;
    unsigned short m_deletedTag;
    unsigned short m_526;
    int m_deleting;
    unsigned char m_532;
    unsigned short m_tag;
    unsigned char m_posY;
    unsigned char m_537;
    int m_emptySelected;
    unsigned short m_544;
};

#endif
