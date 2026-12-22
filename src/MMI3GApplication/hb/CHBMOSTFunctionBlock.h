#ifndef CHBMOSTFUNCTIONBLOCK_H
#define CHBMOSTFUNCTIONBLOCK_H

#pragma interface
#include "CHBFunctionPropSingle.h"

class CHBMOSTFunctionBlock;

void hbSetFunctionBlock(CHBFunctionBase *function, CHBMOSTFunctionBlock *block) __asm__("FUN_0808e878");
unsigned short hbFunctionId(const CHBFunctionBase *function) __asm__("FUN_0808e864");

class CHBFunctionBlockEvent {
public:
    static CHBFunctionBlockEvent *create(const CHBFunctionEvent *event) __asm__("FUN_0808f764");
    virtual ~CHBFunctionBlockEvent();
    virtual void vf08();
    virtual void send();

    CHBEventHandler *m_receiver;
};

class CHBFunctionBlockListeners {
public:
    int count() const { return m_count; }
    CHBEventHandler *const &at(int index) const __asm__("FUN_0808ec4c");

private:
    int m_count;
    int m_4[5];
};

struct CHBFunctionEntry {
    CHBFunctionEntry(const CHBFunctionEntry &other);

    unsigned short m_functionId;
    CHBFunctionBase *m_function;
};

class CHBFunctionMap {
public:
    int count() const { return m_count; }
    const CHBFunctionEntry &at(int index) const __asm__("FUN_0808ee64");
    void insert(const unsigned short &functionId, CHBFunctionBase *const &function) __asm__("FUN_08091414");
    CHBFunctionBase *const &function(int index) const __asm__("FUN_0808ee4c");
    void add(unsigned short functionId, CHBFunctionBase *function) { insert(functionId, function); }

private:
    int m_count;
    int m_4[6];
};

class CHBMOSTDeviceProxy {
public:
    int accepts(const void *address) __asm__("FUN_08097314");
    void cancel(int error) __asm__("FUN_08097e0c");
};

struct CHBDeviceProxyEntry {
    int m_key;
    CHBMOSTDeviceProxy *m_proxy;
};

class CHBDeviceProxyMap {
public:
    int count() const { return m_count; }
    const CHBDeviceProxyEntry &at(int index) const __asm__("FUN_0808ed84");
    CHBMOSTDeviceProxy *const &proxy(int index) const __asm__("FUN_0808ed6c");

private:
    int m_count;
    int m_4[6];
};

enum { BLOCK_REGISTERED = 2 };
enum { EVENT_BLOCK_REGISTERED = 12, EVENT_INSTANCE_CHANGED = 14 };

class CHBMOSTFunctionBlock {
public:
    CHBMOSTDeviceProxy *proxyFor(const void *address) __asm__("FUN_0808edb4");
    void unregisterClient(CHBEventHandler *client) __asm__("FUN_0808ee78");
    void registerClient(CHBEventHandler *client) __asm__("FUN_0808eec8");
    void notifyListeners(const CHBFunctionEvent *event) __asm__("FUN_0808f79c");
    void setInstanceId(unsigned char instanceId) __asm__("FUN_0808f7f8");
    void cancelRequests() __asm__("FUN_0808f044");
    CHBFunctionBase *method(int index) __asm__("FUN_0808f014");
    int methodCount() __asm__("FUN_0808f030");
    void setRegistered() __asm__("FUN_0808f860");
    void addFunction(CHBFunctionBase *function) __asm__("FUN_08091478");
    unsigned short address() const { return m_instanceId | m_fblockId << 8; }

private:
    int m_0;
    unsigned char m_fblockId;
    unsigned char m_instanceId;
    CHBFunctionBlockListeners m_listeners;
    CHBFunctionMap m_functions;
    void *m_broker;
    int m_64[7];
    CHBDeviceProxyMap m_proxies;
    int m_120[7];
    int m_state;
};

#endif
