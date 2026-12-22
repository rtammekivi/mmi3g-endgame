#ifndef CHBFUNCTIONPROPDYNAMICARRAYOFRECORD_H
#define CHBFUNCTIONPROPDYNAMICARRAYOFRECORD_H

#pragma interface
#include "CHBFunctionPropSingle.h"
#include "CHBLogFuncPropDynamicArrayOfRecord.h"

class CHBRecordInsertion {
public:
    CHBRecordInsertion();
    virtual ~CHBRecordInsertion();

    int indexOfTag(unsigned short tag) __asm__("FUN_080a7518");
    void append(CHBParameterArray parameters) __asm__("FUN_080a7a60");
    void deleteRecords() __asm__("FUN_080a799c");

    int m_state;
    unsigned short m_tag;
    unsigned short m_count;
    CHBParameterRecords m_records;
};

class CHBRecordDeletion {
public:
    CHBRecordDeletion();
    virtual ~CHBRecordDeletion();

    int m_state;
    unsigned short m_tag;
    unsigned short m_count;
    int m_complete;
};

class CHBRecordInsertions {
public:
    CHBRecordInsertions();
    ~CHBRecordInsertions();
    int insert(const unsigned long long &requestId, CHBRecordInsertion *const &insertion) __asm__("FUN_080a6368");

    int m_0[8];
};

class CHBRecordDeletions {
public:
    CHBRecordDeletions();
    ~CHBRecordDeletions();
    int insert(const unsigned long long &requestId, CHBRecordDeletion *const &deletion) __asm__("FUN_080a6fd4");

    int m_0[8];
};

class CHBTagList {
public:
    CHBTagList();
    ~CHBTagList();
    void append(const unsigned short &tag) __asm__("FUN_08064768");

    int m_0[4];
};

class CHBFunctionPropDynamicArray : public CHBFunctionProperty {
public:
    CHBFunctionPropDynamicArray();
    virtual ~CHBFunctionPropDynamicArray();

    CHBRecordInsertion *insertion(unsigned long long requestId) __asm__("FUN_080a7ca8");

    unsigned char m_232;
    CHBRecordInsertions m_insertions;
    CHBRecordDeletions m_deletions;
    int m_300;
    int m_304;
    unsigned long long m_308;
    CHBParameterList m_316;
    CHBParameterList m_336;
    CHBParameterList m_356;
    CHBParameterList m_376;
    CHBParameterList m_396;
};

class CHBFunctionPropDynamicArrayOfRecord : public CHBFunctionPropDynamicArray {
public:
    CHBFunctionPropDynamicArrayOfRecord();
    virtual ~CHBFunctionPropDynamicArrayOfRecord();
    virtual void statusSent() __asm__("FUN_080a25b4");
    virtual void beforeStatus() __asm__("FUN_080a2544");
    virtual CHBParameterArray createParameters(unsigned short tag) = 0;

    unsigned long long nextRequestId() __asm__("FUN_080a1770");
    unsigned short tagAt(int index) __asm__("FUN_080a18a0");
    int addInserted(unsigned long long requestId, unsigned short tag) __asm__("FUN_080a18ec");
    int indexOfTag(unsigned short tag) __asm__("FUN_080a19b0");
    unsigned char positionOf(unsigned short tag, CHBParameter *parameter) __asm__("FUN_080a1a20");
    int hasTag(unsigned short tag, CHBSelectedParameters selected) __asm__("FUN_080a261c");
    void insertRecord(CHBParameterArray parameters, int index) __asm__("FUN_080a4b50");
    void collectTags() __asm__("FUN_080a4bdc");
    int isComplete(unsigned short tag, CHBSelectedParameters selected) __asm__("FUN_080a50bc");
    unsigned long long requestInsert(int position) __asm__("FUN_080a63a4");
    unsigned long long requestDelete(int first, int count) __asm__("FUN_080a7010");
    int readTag(CHBMessageStream *stream, unsigned short &tag) __asm__("FUN_080a7438");
    void deleteParameters(CHBParameterArray parameters) __asm__("FUN_080a76e8");

    unsigned char m_416;
    CHBParameterRecords m_records;
    CHBSelectedParameters m_selected;
    unsigned short m_480;
    unsigned char m_482;
    unsigned char m_483;
    int m_484;
    unsigned short m_488;
    unsigned m_requestCount;
    CHBTagList m_tags;
    int m_512;
};

#endif
