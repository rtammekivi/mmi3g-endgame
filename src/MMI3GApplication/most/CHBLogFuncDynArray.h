#ifndef CHBLOGFUNCDYNARRAY_H
#define CHBLOGFUNCDYNARRAY_H

#pragma interface
#include "CHBLogFuncMethodUnclassified.h"
#include "CHBParaStream.h"
#include "CHBParaTag.h"

class CHBLogFuncPropDynamicArrayOfRecord;

struct CHBInsertRequest {
    CHBInsertRequest();

    CHBLogFuncPropDynamicArrayOfRecord *m_array;
    unsigned short m_tag;
    unsigned short m_count;
    CHBMessageStream m_records;
};

struct CHBInsertRequestEntry {
    unsigned short m_senderHandle;
    CHBInsertRequest *m_request;
};

class CHBInsertRequests {
public:
    CHBInsertRequests();
    ~CHBInsertRequests();
    int count() const { return m_count; }
    int find(const unsigned short &senderHandle) __asm__("FUN_08c69c44");
    CHBInsertRequestEntry &at(int index) __asm__("FUN_08c697f0");
    int insert(const unsigned short &senderHandle, CHBInsertRequest *const &request) __asm__("FUN_08c6a534");
    int remove(const unsigned short &senderHandle) __asm__("FUN_08c69d1c");

    int m_count;
    int m_pad4[6];
};

struct CHBDeleteRequest {
    CHBLogFuncPropDynamicArrayOfRecord *m_array;
    unsigned short m_tag;
    unsigned short m_count;
};

struct CHBDeleteRequestEntry {
    unsigned short m_senderHandle;
    CHBDeleteRequest *m_request;
};

class CHBDeleteRequests {
public:
    CHBDeleteRequests();
    ~CHBDeleteRequests();
    int count() const { return m_count; }
    int find(const unsigned short &senderHandle) __asm__("FUN_08c6afbc");
    CHBDeleteRequestEntry &at(int index) __asm__("FUN_08c6ab78");
    int insert(const unsigned short &senderHandle, CHBDeleteRequest *const &request) __asm__("FUN_08c6b8b8");
    int remove(const unsigned short &senderHandle) __asm__("FUN_08c6b094");

    int m_count;
    int m_pad4[6];
};

class CHBLogFuncDynArrayIns : public CHBLogFuncMethodUnclassified {
public:
    CHBLogFuncDynArrayIns();
    virtual ~CHBLogFuncDynArrayIns();
    virtual void readERRORACKMessage(CHBMessageStream *stream);
    virtual void readRESULTACKMessage(CHBMessageStream *stream);
    virtual void createParams(CHBMethodSession *session);
    virtual void initParams(CHBMethodSession *session);
    virtual int start(CHBLogFuncPropDynamicArrayOfRecord *array, unsigned short functionId, unsigned short tag,
        unsigned short count, CHBMessageStream *records);

    int setFunctionId(unsigned short senderHandle, unsigned short functionId) __asm__("FUN_08c694a4");
    int setTag(unsigned short senderHandle, unsigned short tag) __asm__("FUN_08c69540");
    int setCount(unsigned short senderHandle, unsigned short count) __asm__("FUN_08c695dc");
    int setRecords(unsigned short senderHandle, CHBMessageStream records) __asm__("FUN_08c69678");

    CHBInsertRequests m_requests;
    CHBParaTag m_460;
    CHBParaTag m_484;
    CHBParaStream m_508;
    CHBParaTag m_576;
    CHBParaTag m_600;
};

class CHBLogFuncDynArrayDel : public CHBLogFuncMethodUnclassified {
public:
    CHBLogFuncDynArrayDel();
    virtual ~CHBLogFuncDynArrayDel();
    virtual void readERRORACKMessage(CHBMessageStream *stream);
    virtual void readRESULTACKMessage(CHBMessageStream *stream);
    virtual void createParams(CHBMethodSession *session);
    virtual void initParams(CHBMethodSession *session);
    virtual int start(CHBLogFuncPropDynamicArrayOfRecord *array, unsigned short functionId, unsigned short tag,
        unsigned short count);

    int setFunctionId(unsigned short senderHandle, unsigned short functionId) __asm__("FUN_08c6a8f0");
    int setTag(unsigned short senderHandle, unsigned short tag) __asm__("FUN_08c6a98c");
    int setCount(unsigned short senderHandle, unsigned short count) __asm__("FUN_08c6aa28");

    CHBParaTag m_432;
    CHBParaTag m_456;
    CHBParaTag m_480;
    CHBParaTag m_504;
    CHBDeleteRequests m_requests;
};

#endif
