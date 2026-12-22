#ifndef CTEMICSCPSACPROXY_H
#define CTEMICSCPSACPROXY_H

#pragma interface

#include "CHBString.h"

class CInterfaceVersion {
public:
    ~CInterfaceVersion() __asm__("FUN_08084da2");
    CInterfaceVersion &operator=(const CInterfaceVersion &version) __asm__("FUN_0806d09c");

private:
    short m_major;
    short m_minor;
    short m_patch;
};

class CtemicscpSACNotification {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const int &sendResult() const { return m_sendResult; }
    const int &sequence() const { return m_sequence; }

    char m_0[32];
    unsigned m_type;
    unsigned m_id;
    int m_seq;
    char m_44[12];
    CHBString m_text;
    int m_result;
    int m_sendResult;
    CHBString m_data;
    int m_sequence;
};

struct CtemicscpSACReplyMap {
    char m_0[28];
    unsigned *m_ids;
};

extern CtemicscpSACReplyMap sacReplyMap __asm__("d_09d08eb4");

class CtemicscpSACProxy {
public:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int seq) __asm__("FUN_08093a20");
    void handleMessage(const CtemicscpSACNotification &message) __asm__("FUN_089ee854");

private:
    void *m_vptr;
    char m_4[32];
    CInterfaceVersion m_version;
    char m_2a[58];
    CHBString m_text;
    char m_68[20];
    int m_result;
    int m_sendResult;
    CHBString m_data;
    int m_sequence;
};

#endif
