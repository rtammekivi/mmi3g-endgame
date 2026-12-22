#ifndef CPOSIXDEVICE_H
#define CPOSIXDEVICE_H

#pragma interface

#include "CPOSIXInterface.h"

union CPOSIXReceiver {
    struct {
        int m_receiveId;
        unsigned m_offset;
    } m_parts;
    long long m_id;
} __attribute__((packed, aligned(4)));

struct CPOSIXMessageId {
    CPOSIXReceiver m_receiver;
    unsigned m_message;
};

struct CPOSIXRequestKey {
    unsigned m_message;
    CPOSIXReceiver m_receiver;
};

struct CPOSIXRequest {
    CPOSIXRequestKey m_key;
    void *m_buffer;
    int m_16[4];
    unsigned m_blocked : 1;
    int m_36[4];

    int isReady() const { return !m_blocked; }
};

class CPOSIXRequestList {
public:
    CPOSIXRequest *at(unsigned index) const __asm__("FUN_08518256");
    void remove(unsigned index) __asm__("FUN_085184c8");
    unsigned count() const { return m_items ? m_items->m_count : 0; }

private:
    struct Items {
        unsigned m_count;
        unsigned m_capacity;
        CPOSIXRequest m_data[1];
    };

    Items *m_items;
};

class CHBMutex {
public:
    void lock() __asm__("FUN_0806b8b0");
    void unlock() __asm__("FUN_0806b908");

private:
    int m_0[2];
};

class CPOSIXDevice {
public:
    CPOSIXNode *createDirectory(const char *path, CPOSIXNode *parent, int mode) __asm__("FUN_08518430");
    int reply(const CPOSIXMessageId &id, int error) __asm__("FUN_08518630");
    int replyError(const CPOSIXMessageId &id, int error) __asm__("FUN_08518574");

private:
    unsigned findIndex(const CPOSIXRequestKey &key) const __asm__("FUN_085182ec");
    CPOSIXRequest *findRequest(const CPOSIXMessageId &id, int &result, unsigned &index) const __asm__("FUN_08518350");

    int m_0[4];
    CHBMutex m_mutex;
    int m_24[4];
    CPOSIXRequestList m_requests;
    int m_44;
    CPOSIXInterface m_interface;
};

#endif
