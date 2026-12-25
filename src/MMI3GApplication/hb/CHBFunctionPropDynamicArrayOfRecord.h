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

struct CHBRecordInsertionEntry {
    unsigned long long m_requestId;
    CHBRecordInsertion *m_insertion;
};

struct CHBRecordDeletionEntry {
    unsigned long long m_requestId;
    CHBRecordDeletion *m_deletion;
};

class CHBRecordInsertions {
public:
    CHBRecordInsertions();
    ~CHBRecordInsertions();
    int insert(const unsigned long long &requestId, CHBRecordInsertion *const &insertion) __asm__("FUN_080a6368");
    int count() const { return m_count; }
    CHBRecordInsertionEntry &at(int index) __asm__("FUN_080a7660");
    int remove(const unsigned long long &requestId) __asm__("FUN_080a5e84");

    int m_count;
    int m_4[7];
};

class CHBRecordDeletions {
public:
    CHBRecordDeletions();
    ~CHBRecordDeletions();
    int insert(const unsigned long long &requestId, CHBRecordDeletion *const &deletion) __asm__("FUN_080a6fd4");
    int count() const { return m_count; }
    CHBRecordDeletionEntry &at(int index) __asm__("FUN_080a7674");
    int remove(const unsigned long long &requestId) __asm__("FUN_080a662c");

    int m_count;
    int m_4[7];
};

class CHBTagList {
public:
    CHBTagList();
    ~CHBTagList();
    void append(const unsigned short &tag) __asm__("FUN_08064768");
    int count() const { return m_count; }
    int indexOf(const unsigned short &tag) const __asm__("FUN_080642d0");

    int m_count;
    int m_4[3];
};

class CHBFunctionPropDynamicArray : public CHBFunctionProperty {
public:
    CHBFunctionPropDynamicArray();
    virtual ~CHBFunctionPropDynamicArray();

    CHBRecordInsertion *insertion(unsigned long long requestId) __asm__("FUN_080a7ca8");
    CHBRecordDeletion *deletion(unsigned long long requestId) __asm__("FUN_080a7cf0");
    void deleteSessions() __asm__("FUN_080a7d38");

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
    virtual int canCreateSTATUSMessage() __asm__("FUN_080a5648");
    virtual void readSETMessage(CHBMessageStream *stream, int receiver) __asm__("FUN_080a38cc");
    virtual void readSETGETMessage(CHBMessageStream *stream, int receiver) __asm__("FUN_080a29ec");
    virtual void readGETMessage(CHBMessageStream *stream, int receiver) __asm__("FUN_080a2020");
    virtual void readINCMessage(CHBMessageStream *stream, int receiver) __asm__("FUN_080a1e7c");
    virtual void readDECMessage(CHBMessageStream *stream, int receiver) __asm__("FUN_080a1cd8");
    virtual CHBParameterArray createParameters(unsigned short tag) = 0;
    virtual int recordCount();
    virtual void vf78();
    virtual void vf7c();
    virtual void vf80();
    virtual void vf84();
    virtual int sendAutoStatusAt(int receiver, int single, unsigned short tag, unsigned char posY) __asm__("FUN_080a58f4");
    virtual void writeStatus(CHBMessageStream *stream);

    unsigned long long nextRequestId() __asm__("FUN_080a1770");
    unsigned short tagAt(int index) __asm__("FUN_080a18a0");
    int addInserted(unsigned long long requestId, unsigned short tag) __asm__("FUN_080a18ec");
    int indexOfTag(unsigned short tag) __asm__("FUN_080a19b0");
    unsigned char positionOf(unsigned short tag, CHBParameter *parameter) __asm__("FUN_080a1a20");
    int hasTag(unsigned short tag, CHBSelectedParameters selected) __asm__("FUN_080a261c");
    void createEndRecord() __asm__("FUN_080a4a54");
    void insertRecord(CHBParameterArray parameters, int index) __asm__("FUN_080a4b50");
    void collectTags() __asm__("FUN_080a4bdc");
    int isComplete(unsigned short tag, CHBSelectedParameters selected) __asm__("FUN_080a50bc");
    unsigned long long requestInsert(int position) __asm__("FUN_080a63a4");
    unsigned long long requestDelete(int first, int count) __asm__("FUN_080a7010");
    int readTag(CHBMessageStream *stream, unsigned short &tag) __asm__("FUN_080a7438");
    void deleteParameters(CHBParameterArray parameters) __asm__("FUN_080a76e8");
    void writeRecords(CHBMessageStream *stream, unsigned short tag, unsigned char position) __asm__("FUN_080a1a9c");
    int recordIndex(unsigned short tag) __asm__("FUN_080a1cc4");
    CHBParameter *insertedTag(unsigned long long requestId, int index, int position, unsigned short &tag) __asm__("FUN_080a27e4");
    void removeRecord(CHBParameterArray parameters) __asm__("FUN_080a4820");
    void collectSelectedTags() __asm__("FUN_080a5588");
    void readInsertion(unsigned long long requestId, unsigned short tag, unsigned short quantity, CHBMessageStream *stream)
        __asm__("FUN_080a6440");
    int finishInsertion(unsigned long long requestId, int successful) __asm__("FUN_080a5ec0");
    int finishDeletion(unsigned long long requestId, int successful) __asm__("FUN_080a6668");
    void readDeletion(unsigned long long requestId, unsigned short tag, unsigned short quantity, int complete)
        __asm__("FUN_080a70bc");
    int readRecords(CHBMessageStream *stream, CHBRecordInsertion *insertion) __asm__("FUN_080a7ac8");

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
