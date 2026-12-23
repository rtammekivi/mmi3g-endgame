#ifndef CGPROVIDER_H
#define CGPROVIDER_H

#include "CGRouteViewControl.h"

struct CGMapPosition {
    CGMapPosition &operator=(const CGMapPosition &other)
    {
        m_x = other.m_x;
        return *this;
    }

    double m_x;
};

struct CGProviderClient {
    int m_id;
    void *m_client;
};

struct CGProviderClientList {
    CGProviderClient &at(int index) __asm__("FUN_0933fb10");
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CGProviderClient *m_data;
    CGProviderClient m_default;
};

class CGPositionedArea;

class CGAreaHistory {
public:
    int add(const CGPositionedArea &area) __asm__("FUN_08d2c62c");
};

const CGMapPosition &positionOf(const CGPositionedArea &area, int index) __asm__("FUN_08d35678");

class CGProvider {
public:
    void *findClient(int id) __asm__("FUN_0933fb48");
    void setArea(const CGPositionedArea &area) __asm__("FUN_0933fe74");

private:
    void updateArea() __asm__("FUN_0933fbc4");

    int m_0[10];
    CGProviderClientList m_clients;
    int m_60[4];
    CGAreaHistory m_history;
    char m_77[415];
    CGMapPosition m_position;
    char m_500[272];
    CHBMutex m_mutex;
};

#endif
