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

class CGMapHydraClient {
public:
    CGMapHydraClient();
    virtual ~CGMapHydraClient();

private:
    void connect() __asm__("FUN_0934918c");

    int m_connection;
    int m_state;
    CGHydraRequests m_requests;
    short m_thread;
};

#endif
