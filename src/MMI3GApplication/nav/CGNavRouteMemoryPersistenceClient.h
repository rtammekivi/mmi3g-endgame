#ifndef CGNAVROUTEMEMORYPERSISTENCECLIENT_H
#define CGNAVROUTEMEMORYPERSISTENCECLIENT_H

#pragma interface

#include "CGNavPersistence.h"
#include "CGNavRouteMemory.h"

struct CPersistenceVersion {
    unsigned short majorVersion;
    unsigned short minorVersion;
};

class CPersistence {
public:
    CPersistence();
    virtual ~CPersistence();
    virtual void v2();
    virtual void v3();
    virtual void requestProfileData(const unsigned char &setId, const CPersistenceVersion &version, const CMostPayload &data);
    virtual void requestGeneralData(const unsigned char &setId, const CPersistenceVersion &version, const CMostPayload &data);
    virtual void requestStoreGeneralPersistency();
    virtual void requestStoreProfilePersistency();
    virtual void responseStoreGeneralPersistency(const CHBString &role);
    virtual void responseStoreProfilePersistency(const CHBString &role);
    virtual void v10();
    virtual void v11();

private:
    int m_4[26];
};

class CPersistencyClient {
public:
    CPersistencyClient();
    virtual ~CPersistencyClient();
    virtual void processEvent();

private:
    int m_4[3];
};

class CPersistencyKey {
public:
    CPersistencyKey(int a, int b);
    ~CPersistencyKey();

private:
    int m_0[2];
};

class CPersistencyProxy {
public:
    static CPersistencyProxy *get(const char *role) __asm__("FUN_0852954c");
    static void release(const char *role) __asm__("FUN_085295a8");
    void registerRole(const CHBString &role) __asm__("FUN_08529688");
    void unregisterRole(const CHBString &role) __asm__("FUN_085296cc");
    int requestWrite(CPersistencyClient *client, const CHBString &role, int item, const CPersistencyKey &key,
                     const CMostPayload &stream, const int &type, const int &user) __asm__("FUN_08529710");
};

CMostStream &operator<<(CMostStream &stream, const unsigned long &value) __asm__("FUN_0805e9f6");
CMostStream &operator<<(CMostStream &stream, const CGNavRouteMemoryContainer &container) __asm__("FUN_08158d3c");
CMostPayloadBase &operator>>(CMostPayloadBase &stream, unsigned long &value) __asm__("FUN_0805e9d8");
CMostPayloadBase &operator>>(CMostPayloadBase &stream, CGNavRouteMemoryContainer &container) __asm__("FUN_081590e0");

class CGNavRouteMemoryPersistenceClient : public CGNavRouteMemoryPersistence,
                                          public CPersistence,
                                          public CPersistencyClient {
public:
    CGNavRouteMemoryPersistenceClient(const CHBString &name, CGNavRouteMemoryVector &routes, const CHBString &role,
                                      CGNavPersistenceClient *listener, int magicNumber, const int &user);
    virtual void read() __asm__("FUN_08159228");
    virtual void write() __asm__("FUN_081595e8");
    virtual void enable() __asm__("FUN_08159250");
    virtual ~CGNavRouteMemoryPersistenceClient();
    virtual void requestProfileData(const unsigned char &setId, const CPersistenceVersion &version, const CMostPayload &data)
        __asm__("FUN_0815942c");
    virtual void requestGeneralData(const unsigned char &setId, const CPersistenceVersion &version, const CMostPayload &data)
        __asm__("FUN_0815979c");
    virtual void addItem(unsigned index, const CMostPayload &data) __asm__("FUN_08159a5c");
    virtual void requestStoreGeneralPersistency() __asm__("FUN_081594ac");
    virtual void requestStoreProfilePersistency() __asm__("FUN_08159524");
    virtual void processEvent() __asm__("FUN_0815959c");

private:
    CHBString m_name;
    CHBString m_role;
    int m_user;
    CGNavRouteMemoryVector &m_routes;
    CGNavRouteMemoryVector m_items;
    CGNavPersistenceClient *m_listener;
    unsigned m_expected;
    unsigned long m_magicNumber;
    CPersistencyProxy *m_proxy;
    unsigned m_received;
};

#endif
