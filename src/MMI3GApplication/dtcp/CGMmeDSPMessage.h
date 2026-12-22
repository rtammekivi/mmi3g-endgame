#ifndef CGMMEDSPMESSAGE_H
#define CGMMEDSPMESSAGE_H

#pragma interface

class CGMmeDSPMessage {
public:
    enum { MaxDataSize = 238, MaxSize = 254, HeaderWords = 3 };

    CGMmeDSPMessage();
    ~CGMmeDSPMessage();
    void setData(const void *data, int size) __asm__("FUN_08fe9660");
    void appendChecksum() __asm__("FUN_08fe9722");

    unsigned char m_words;
    union {
        int m_payload[1];
        unsigned char m_bytes[256];
        struct {
            unsigned short m_target;
            unsigned short m_source;
            unsigned char m_fblockId;
            unsigned char m_instanceId;
            unsigned short m_functionId;
            unsigned char m_opType;
            unsigned short m_dataSize;
            unsigned char m_data[238];
        };
    };
};

#endif
