#ifndef CSWDLEVENTMESSAGE_H
#define CSWDLEVENTMESSAGE_H

struct CSwdlMessageKey {
    CSwdlMessageKey(int id, int, int);
    ~CSwdlMessageKey();

    int m_0[5];
};

struct CSwdlEventMessage {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void send();

    int m_4[8];
    int m_value;
};

CSwdlEventMessage *createEventMessage(const CSwdlMessageKey &key) __asm__("FUN_08614a1c");

#endif
