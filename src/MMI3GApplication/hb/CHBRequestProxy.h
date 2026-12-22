#ifndef CHBREQUESTPROXY_H
#define CHBREQUESTPROXY_H

#pragma interface

struct CHBRequestMessage {
    char m_0[52];
    int m_sequence;
};

class CHBRequestProxy {
protected:
    void attach(unsigned responseId, int sequence, const void *owner) __asm__("FUN_08094130");
    void post(CHBRequestMessage *message) __asm__("FUN_08093164");

    char m_0[16];
    int m_sequence;
};

#endif
