#ifndef CSWDLEVENTMESSAGE_H
#define CSWDLEVENTMESSAGE_H

#pragma interface

class CSwdlMessage {
public:
    CSwdlMessage();
    virtual ~CSwdlMessage();
    virtual void v2();
    virtual void send();

private:
    int m_4[4];
};

struct CSwdlMessageKey {
    CSwdlMessageKey(int id, int, int);
    virtual ~CSwdlMessageKey();

    int m_id;
    int m_8;
    int m_c;
    int m_value;
};

struct CSwdlEventMessage : public CSwdlMessage {
    CSwdlEventMessage(const CSwdlMessageKey &key);
    virtual ~CSwdlEventMessage();

    CSwdlMessageKey m_key;
};

CSwdlEventMessage *createEventMessage(const CSwdlMessageKey &key) __asm__("FUN_08614a1c");

#endif
