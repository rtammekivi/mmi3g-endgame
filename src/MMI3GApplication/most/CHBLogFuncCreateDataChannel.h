#ifndef CHBLOGFUNCCREATEDATACHANNEL_H
#define CHBLOGFUNCCREATEDATACHANNEL_H

#pragma interface
#include "CHBLogFuncMethodUnclassified.h"
#include "CHBParaTag.h"

class CHBLogFuncMotherDataChannel;

struct CHBCreateRequestEntry {
    unsigned short m_senderHandle;
    CHBLogFuncMotherDataChannel *m_mother;
};

class CHBCreateRequests {
public:
    CHBCreateRequests();
    ~CHBCreateRequests();
    int count() const { return m_count; }
    int find(const unsigned short &senderHandle) __asm__("FUN_08c6ca5c");
    CHBCreateRequestEntry &at(int index) __asm__("FUN_08c6c5c0");
    int insert(const unsigned short &senderHandle, CHBLogFuncMotherDataChannel *const &mother) __asm__("FUN_08c6cd14");
    int remove(const unsigned short &senderHandle) __asm__("FUN_08c6ce58");

    int m_count;
    int m_pad4[6];
};

class CHBLogFuncCreateDataChannel : public CHBLogFuncMethodUnclassified {
public:
    CHBLogFuncCreateDataChannel();
    virtual ~CHBLogFuncCreateDataChannel();
    virtual void reset();
    virtual void readERRORACKMessage(CHBMessageStream *stream);
    virtual void readRESULTACKMessage(CHBMessageStream *stream);
    virtual void createParams(CHBMethodSession *session);
    virtual void initParams(CHBMethodSession *session);

    int setFunctionId(unsigned short senderHandle, int functionId) __asm__("FUN_08c6c3bc");
    int selectResult(unsigned short senderHandle) __asm__("FUN_08c6c420");
    unsigned short channelFunctionId(unsigned short senderHandle) __asm__("FUN_08c6c48c");
    unsigned short start(CHBLogFuncMotherDataChannel *mother) __asm__("FUN_08c6cd50");

    CHBParaTag m_432;
    CHBParaTag m_456;
    CHBParaTag m_480;
    CHBCreateRequests m_requests;
};

#endif
