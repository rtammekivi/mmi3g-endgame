#ifndef CGNAVDEVAMCLIENT_H
#define CGNAVDEVAMCLIENT_H

#pragma interface

#include "CGNavDevStateMachines.h"

const char *navAudioSourceName(int source) __asm__("FUN_08d84db0");

class CAudioManagementEvent {
public:
    const unsigned &id() const { return m_id; }

private:
    int m_0[7];
    unsigned m_id;
};

class CGNavDevAMClient;

class CNavAudioManagementProxy {
public:
    void request(unsigned id, CGNavDevAMClient *client) __asm__("FUN_0839085c");
    void remove(unsigned id, CGNavDevAMClient *client) __asm__("FUN_08390870");
    void registerSource(const int &source, unsigned char block, unsigned char instance, int number) __asm__("FUN_08390948");
    void fadeToConnection(const int &sink, const int &source) __asm__("FUN_08390b34");
    int state() const { return m_state; }
    const int &registered() const { return m_registered; }
    const int &source() const { return m_source; }
    const int &sink() const { return m_sink; }

private:
    int m_0[25];
    int m_registered;
    int m_68[33];
    int m_state;
    int m_f0[10];
    int m_source;
    int m_11c;
    int m_sink;
};

class CGNavDevAMClient {
public:
    virtual ~CGNavDevAMClient();
    virtual void onMessage(const CAudioManagementEvent &event) __asm__("FUN_08d84df0");
    virtual void connect(int block, unsigned char instance) __asm__("FUN_08d84bdc");
    virtual void disconnect() __asm__("FUN_08d84ce0");
    virtual CHBString toString() const __asm__("FUN_08d85054");

private:
    int m_4[3];
    CNavAudioManagementProxy *m_proxy;
    unsigned char m_block;
    unsigned char m_instance;
    CGNavDevAFA *m_announcements;
    int m_announcementSource;
    int m_mixSource;
};

#endif
