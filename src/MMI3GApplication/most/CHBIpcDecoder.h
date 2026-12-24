#ifndef CHBIPCDECODER_H
#define CHBIPCDECODER_H

#pragma interface

#include "HBNal.h"

extern "C" void *memset(void *data, int value, unsigned size);

struct CHBIpcListener {
    void (*v0)();
    void (*v4)();
    void (*v8)();
    void (*onEvent)(int event, unsigned short size, const unsigned char *data);
    void (*onNodeAddress)(unsigned short address);
    void (*onNodePosition)(unsigned char position);
    void (*v24)();
    void (*v28)();
    void (*v32)();
    void (*v36)();
    void (*onRegister)(unsigned char address, unsigned char value);
    void (*onStatus)(unsigned char a, unsigned char b, unsigned char c);
    void (*onError)(unsigned char a, unsigned char b);
    void (*v52)();
    void (*onAllocation)(unsigned short size, const unsigned char *data);
};

class CHBIpcProtocolClient {
public:
    virtual int onReceived(int type, unsigned char size, const unsigned char *data) = 0;
    virtual void onSent(int result, void *data, unsigned short size) = 0;
    virtual ~CHBIpcProtocolClient();
};

class CHBIpcProtocol {
public:
    CHBIpcProtocol();
    int init(int channel, int frameSize, CHBIpcProtocolClient *client, int transmitPriority, int receivePriority)
        __asm__("FUN_093ca110");
    int send(unsigned short size, unsigned char *data, int isUrgent) __asm__("FUN_093ca948");

private:
    int m_0[21];
};

struct CHBIpcFragments {
    CHBIpcFragments() { memset(this, 0, sizeof *this); }

    unsigned char m_data[4096];
    unsigned short m_size;
    unsigned char m_sequence;
};

typedef void (*CHBIpcEventCallback)(unsigned short event, unsigned short size, const unsigned char *data);
typedef void (*CHBIpcMessageCallback)(CGNalMessage *message);

class CHBIpcDecoder : public CHBIpcProtocolClient {
public:
    CHBIpcDecoder();
    virtual int onReceived(int type, unsigned char size, const unsigned char *data) __asm__("FUN_093c8634");
    virtual void onSent(int result, void *data, unsigned short size) __asm__("FUN_093c8934");
    virtual ~CHBIpcDecoder();
    int init(CHBIpcListener *listener, CHBIpcEventCallback eventCallback, CHBIpcMessageCallback messageCallback,
        int transmitPriority, int receivePriority) __asm__("FUN_093c78e4");
    int write(const unsigned char *data, unsigned short size) __asm__("FUN_093c7a00");
    int writeInitResource(const char *name, const CGNalStream &data, const CGNalStream &additionalData)
        __asm__("FUN_093c7bb0");
    int writeFreeResource(const char *name) __asm__("FUN_093c7cd0");
    int send(const CGNalMessage &message) __asm__("FUN_093c7d7c");
    void read() __asm__("FUN_093c8410");

private:
    void decodeStatus(unsigned short size, const unsigned char *data) __asm__("FUN_093c7ee4");
    void decodeEvent(unsigned short size, const unsigned char *data) __asm__("FUN_093c7f90");
    void assembleEvent(int size, const unsigned char *data) __asm__("FUN_093c8294");
    void handleTransmitStatus(CGNalMessage *message) __asm__("FUN_093c84e0");

    CHBIpcListener *m_listener;
    CHBIpcEventCallback m_eventCallback;
    CHBIpcMessageCallback m_messageCallback;
    CHBIpcFragments m_fragments;
    int m_channel;
    CHBIpcProtocol m_protocol;
    unsigned char m_allocation[2];
    unsigned short m_nodeAddress;
    unsigned char m_buffer[254];
};

#endif
