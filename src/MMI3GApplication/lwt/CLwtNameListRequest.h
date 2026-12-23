#ifndef CLWTNAMELISTREQUEST_H
#define CLWTNAMELISTREQUEST_H

#pragma interface

#include "CLwtJobBase.h"
#include "CLwtListReply.h"
#include "CLwtNameList.h"

struct CLwtPoiResultEntry;

class CLwtEntryDetail {
public:
    virtual ~CLwtEntryDetail();
    virtual int write(const SLwtNameResult &result, void *entry) = 0;
    virtual int writePoi(const CLwtPoiResultEntry &poi, void *entry) = 0;
    unsigned getSize() const __asm__("FUN_08f1e54c");
};

class CLwtEntryDetails {
public:
    void select(unsigned flags, const void *position) __asm__("FUN_0938b124");
    CLwtEntryDetail **getDetails(unsigned short *amount) __asm__("FUN_0938b314");

private:
    int m_values[159];
};

class CLwtNameListRequest : public CLwtJobBase {
public:
    enum { VerifyColumn = 1, VerifyResult = 2, VerifyNever = 3 };

    CLwtNameListRequest();
    virtual ~CLwtNameListRequest();
    virtual int handleRequest(CNavDataQueue *queue) __asm__("FUN_08f1ea84");

    void *writeEntry(CLwtListReply *reply, SLwtNameResult *result, int isSelectable, int isFinal) __asm__("FUN_08f1e85c");
    void getVerificationMode(const CISLitColumns *columns, int *selectable, int *final) __asm__("FUN_08f1e93c");
    void verify(CISLitColumns *columns, const char *text, int *isSelectable, int *isFinal) __asm__("FUN_08f1e9bc");

private:
    CLwtEntryDetails m_details;
    char m_nameFormat[12];
    char m_cityFormat[12];
    char m_stateFormat[12];
};

#endif
