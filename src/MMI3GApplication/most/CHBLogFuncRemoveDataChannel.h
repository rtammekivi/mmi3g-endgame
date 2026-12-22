#ifndef CHBLOGFUNCREMOVEDATACHANNEL_H
#define CHBLOGFUNCREMOVEDATACHANNEL_H

#pragma interface
#include "CHBLogFuncMethodUnclassified.h"
#include "CHBParaTag.h"

class CHBLogFuncMotherDataChannel;

struct CHBRemoveRequest {
    CHBLogFuncMotherDataChannel *m_mother;
    unsigned short m_functionId;
};

struct CHBRemoveRequestEntry {
    unsigned short m_senderHandle;
    CHBRemoveRequest *m_request;
};

class CHBRemoveRequests {
public:
    CHBRemoveRequests();
    ~CHBRemoveRequests();
    int count() const { return m_count; }
    int find(const unsigned short &senderHandle) __asm__("FUN_08c5a1b8");
    CHBRemoveRequestEntry &at(int index) __asm__("FUN_08c59dec");
    int insert(const unsigned short &senderHandle, CHBRemoveRequest *const &request) __asm__("FUN_08c5a910");
    int remove(const unsigned short &senderHandle) __asm__("FUN_08c5a290");
    void removeAt(int index) __asm__("FUN_08c5a534");

    int m_count;
    int m_pad4[6];
};

class CHBLogFuncRemoveDataChannel : public CHBLogFuncMethodUnclassified {
public:
    CHBLogFuncRemoveDataChannel();
    virtual ~CHBLogFuncRemoveDataChannel();
    virtual void readERRORACKMessage(CHBMessageStream *stream);
    virtual void readRESULTACKMessage(CHBMessageStream *stream);
    virtual void createParams(CHBMethodSession *session);
    virtual void initParams(CHBMethodSession *session);

    int setFunctionId(unsigned short senderHandle, unsigned short functionId) __asm__("FUN_08c59cd4");
    int start(CHBLogFuncMotherDataChannel *mother, unsigned short functionId) __asm__("FUN_08c5a94c");

    CHBParaTag m_432;
    CHBParaTag m_456;
    CHBRemoveRequests m_requests;
};

#endif
