#ifndef CHBNETSERVICEINTERFACES_H
#define CHBNETSERVICEINTERFACES_H

#pragma interface

#include "CHBStub.h"

extern const char hbEmptyString[] __asm__("d_09a31390");

class CHBString {
public:
    CHBString() : m_p(hbEmptyString) {}
    CHBString &operator=(const CHBString &other) __asm__("FUN_080641d0");

private:
    const char *m_p;
};

class CHBStream {
public:
    CHBStream();
    CHBStream &operator=(const CHBStream &other) __asm__("FUN_0807d6b4");

private:
    int m_0[6];
};

class CInterfaceVersion {
public:
    ~CInterfaceVersion();
    CInterfaceVersion &operator=(const CInterfaceVersion &version) __asm__("FUN_0806d09c");

private:
    short m_0[3];
};

struct CHBInterfaceMessage {
    enum {
        RESPONSE = 0x200,
        RESPONSE_ERROR,
        ATTRIBUTE,
        ATTRIBUTE_ERROR,
        REQUEST_REJECTED,
        REQUEST_FAILED,
        INTERFACE_VERSION = 0xfffffffe
    };

    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");

    char m_0[32];
    unsigned m_type;
    unsigned m_id;
    int m_sequence;
    char m_44[8];
    int m_requestSequence;
};

struct CHBInterfaceEvents {
    char m_0[28];
    unsigned *m_responses;
};

class CHBInterfaceProxy {
protected:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");
    void subscribe(unsigned id, int sequence, void *listener) __asm__("FUN_08094130");
    void post(CHBInterfaceMessage *message) __asm__("FUN_08093164");

    char m_0[16];
    int m_sequence;
    char m_20[16];
    CInterfaceVersion m_version;
    char m_42[58];
};

#endif
