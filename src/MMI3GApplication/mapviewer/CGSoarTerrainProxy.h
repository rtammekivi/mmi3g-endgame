#ifndef CGSOARTERRAINPROXY_H
#define CGSOARTERRAINPROXY_H

#pragma interface

#include "CGAccessorMap.h"

int pthread_mutex_lock(void *mutex) __asm__("FUN_0804c770");
int pthread_mutex_unlock(void *mutex) __asm__("FUN_0804bd28");

class CHBMutex {
public:
    CHBMutex(int isRecursive, int isShared);
    ~CHBMutex();
    void lock() { pthread_mutex_lock(m_0); }
    void unlock() { pthread_mutex_unlock(m_0); }

private:
    int m_0[2];
};

struct CGClientNotification {
    const int &getType() const { return m_type; }
    const unsigned &getId() const { return m_id; }

    int m_type;
    unsigned m_id;
};

class CGClientListener {
public:
    virtual void processEvent(const CGClientNotification &notification) = 0;
};

class CGSoarHydraAccessor {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual CGSoarAccessor *soar();
};

struct CGSoarResult {
    int m_0[11];
    CGSoarHydraAccessor *m_accessor;
    int m_state;
};

class CGSoarLayer {
public:
    virtual ~CGSoarLayer();
    unsigned getId() const { return m_id; }

    unsigned m_id;
    int m_columns;
};

class CGLayerDescription {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual CGSoarLayer *soar();
};

struct CGLayerDescriptions {
    CGLayerDescription *const &operator[](int index) const __asm__("FUN_0807193c");
    int size() const { return m_count; }

    int m_count;
    int m_capacity;
    CGLayerDescription **m_data;
    CGLayerDescription *m_default;
};

class CGSoarClient {
public:
    void requestContainer(CGClientListener *listener, unsigned layer, unsigned long long container)
        __asm__("FUN_08c83da0");
    void releaseContainer(CGSoarAccessor *accessor) __asm__("FUN_08c83e8c");
    void addListener(unsigned events, CGClientListener *listener) __asm__("FUN_08c861c4");

    char m_0[4220];
    CGSoarResult m_result;
    int m_4272[4];
    CGLayerDescriptions m_layers;
};

struct CGAccessorMapMessage {
    CGAccessorMap *getMap() const __asm__("FUN_0935742c");

    CGAccessorMap *m_map;
    int m_priority;
    int m_type;
    CGSoarAccessor *m_accessor;
};

struct CGAccessorMapNotification {
    int m_0[5];
    CGAccessorMapMessage m_message;
};

class CGAccessorMapListener {
public:
    CGAccessorMapListener();
    virtual ~CGAccessorMapListener();
    virtual void processEvent(const CGAccessorMapNotification &event) = 0;
    void connect() __asm__("FUN_09353894");
    void disconnect() __asm__("FUN_093538b0");

private:
    int m_4[3];
};

class CGSoarTerrainProxy : public CGClientListener, public CGAccessorMapListener {
public:
    CGSoarTerrainProxy(CGSoarClient *client);
    virtual void processEvent(const CGClientNotification &notification) __asm__("FUN_09353c0c");
    virtual ~CGSoarTerrainProxy();
    virtual void processEvent(const CGAccessorMapNotification &event) __asm__("FUN_093539c0");

    CGAccessorMap &accessors() { return m_accessors; }
    int getLevelCount(unsigned short &count) __asm__("FUN_09353844");

private:
    CGSoarAccessor *takeAccessor() __asm__("FUN_093538cc");
    void requestNext() __asm__("FUN_0935392c");
    CGSoarLayer *findLayer() const;

    float m_minimum;
    float m_maximum;
    CGSoarClient *m_client;
    CGSoarLayer *m_layer;
    CHBMutex m_mutex;
    CGAccessorMap m_accessors;
};

#endif
