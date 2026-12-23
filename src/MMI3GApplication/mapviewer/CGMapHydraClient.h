#ifndef CGMAPHYDRACLIENT_H
#define CGMAPHYDRACLIENT_H

#pragma interface

int hbThreadId() __asm__("FUN_08083014");

struct CGHydraRequestList {
    CGHydraRequestList(int capacity);

    int m_values[3];
};

struct CGHydraRequests : CGHydraRequestList {
    CGHydraRequests(int capacity) : CGHydraRequestList(capacity), m_pending(0) {}

    int m_pending;
};

struct CGMapHydraEvent {
    int m_type;
    unsigned m_event;
};

class CGMapHydraClient {
public:
    CGMapHydraClient();
    virtual ~CGMapHydraClient();
    void processEvent(const CGMapHydraEvent *event) __asm__("FUN_09349340");

private:
    void connect() __asm__("FUN_0934918c");
    void disconnect() __asm__("FUN_0934916c");
    void sendRequests() __asm__("FUN_093492f8");

    int m_connection;
    int m_state;
    CGHydraRequests m_requests;
    unsigned short m_thread;
};

#endif
