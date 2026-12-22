#ifndef CGGENLOGDEVREG_H
#define CGGENLOGDEVREG_H

#include "CHBClientBase.h"
#include "CHBTrace.h"

#pragma interface

class CGGenLogDevReg;

class CLogDevController {
public:
    virtual ~CLogDevController();
    void addClient(void *client) __asm__("FUN_0903d278");
};

class CLogDevControllerFactory {
public:
    virtual CLogDevController *create(unsigned short address);
};

struct CCentralRegistryEntry {
    unsigned short m_0;
    unsigned short m_address;
    short m_4;
};

class CCentralRegistryList {
public:
    CCentralRegistryList(const CCentralRegistryList &other);
    ~CCentralRegistryList();
    int count() const { return m_count; }
    const CCentralRegistryEntry &operator[](int index) const __asm__("FUN_08085cd4");

private:
    int m_count;
    int m_4[7];
};

class CServiceBrokerProxy {
public:
    static CServiceBrokerProxy *attach(const char *name) __asm__("FUN_08089fc0");
    static void detach(const char *name, int count) __asm__("FUN_08089f9c");
    void request(int id, CHBClient_093d6fb8 *client) __asm__("FUN_0808a094");
    CCentralRegistryList registry(int &state) const
    {
        state = m_state;
        return m_registry;
    }

    int m_0[25];
    CCentralRegistryList m_registry;
    int m_132[78];
    int m_state;
};

struct CRegistryEvent {
    int m_0[7];
    unsigned m_id;
};

class CGSBNotCon : public CHBClient_093d6fb8 {
public:
    CGSBNotCon(CGGenLogDevReg *registry, const char *broker);
    virtual ~CGSBNotCon();
    virtual void onMessage(CHBMessage *message);
    void processEvent(const CRegistryEvent &event) __asm__("FUN_09039504");

private:
    CGGenLogDevReg *m_registry;
    CServiceBrokerProxy *m_proxy;
    const char *m_broker;
};

struct CLogDevControllerEntry {
    CLogDevControllerEntry &operator=(const CLogDevControllerEntry &other) __asm__("FUN_09038f70");

    unsigned short m_address;
    CLogDevController *m_controller;
};

class CLogDevControllerMap {
public:
    CLogDevControllerMap();
    ~CLogDevControllerMap();
    int count() const { return m_count; }
    int indexOf(const unsigned short &address) const __asm__("FUN_09038ee8");
    CLogDevControllerEntry &at(int index) __asm__("FUN_09038c08");
    int insert(const unsigned short &address, CLogDevController *const &controller) __asm__("FUN_0903938c");
    void remove(int index) __asm__("FUN_09039004");

private:
    int m_count;
    int m_4[6];
};

class CLogDevClientList {
public:
    CLogDevClientList();
    ~CLogDevClientList();
    int count() const { return m_count; }
    void *&at(int index) __asm__("FUN_0805f3e4");

private:
    int m_count;
    int m_4[3];
};

class CBlockList {
public:
    CBlockList(const CBlockList &other);
    ~CBlockList();
    int indexOf(const unsigned char &block) const __asm__("FUN_08346f6c");

private:
    int m_0[4];
};

class CGGenLogDevReg {
public:
    CGGenLogDevReg(const char *broker, CLogDevControllerFactory *factory, const CBlockList &blocks);
    virtual ~CGGenLogDevReg();
    CLogDevController *regNewLogDevCtrl(unsigned short address) __asm__("FUN_090393c8");
    void update(const CCentralRegistryList &registry) __asm__("FUN_09039488");

private:
    CGSBNotCon m_4;
    CLogDevControllerMap m_32;
    CLogDevClientList m_60;
    CLogDevControllerFactory *m_76;
    CBlockList m_80;
};

#endif
