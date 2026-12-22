#ifndef CHBPROXY_H
#define CHBPROXY_H

#pragma interface

class CInterfaceVersion {
public:
    ~CInterfaceVersion();
    CInterfaceVersion &operator=(const CInterfaceVersion &v) __asm__("FUN_0806d09c");
    short m_major;
    short m_minor;
    short m_patch;
};

class CHBProxyMessage {
public:
    enum { Response = 0x200, RequestError, Attribute, AttributeError, RequestRejected, RequestCancelled };
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    char m_0[32];
    unsigned m_type;
    unsigned m_id;
    int m_sequence;
    char m_44[12];
};

struct CHBProxyRequestMap {
    char m_0[28];
    unsigned *m_responseIds;
};

class CHBProxy {
public:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned responseId, unsigned id, unsigned type, int sequence) __asm__("FUN_08093a20");

protected:
    char m_0[36];
    CInterfaceVersion m_version;
    char m_42[58];
};

#endif
