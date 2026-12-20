#ifndef CDOMAINHANDLER_H
#define CDOMAINHANDLER_H

#include "CHBTrace.h"

class CDomainRequester {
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
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void responseDomain(const int &domain, const int &state);
};

struct SDomainOwner {
    char pad[536];
    CDomainRequester requester;
};

struct SDomainState {
    int pending;
    int started;
};

struct CPackageIdList {
    int count;
    int *at(int index) __asm__("FUN_08073230");
};

struct CPackageMap {
    int count;
    int *at(int index) __asm__("FUN_0865d038");
    int find(const int &key) __asm__("FUN_0865ff88");
    void set(const int &key, const int &value) __asm__("FUN_086650b4");
};

class CDomain {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int init(int owner, int id);
    virtual int request(int state) __asm__("FUN_088de384");
    virtual void v6();
    virtual int update() __asm__("FUN_088de4fc");
    virtual void responded();
    void setPackageState(int package, int state) __asm__("FUN_088de640");

    CPackageIdList ids;
    int pad[3];
    CPackageMap packages;
    int pad2[6];
    SDomainOwner *owner;
    int id;
    int response;
    int requested;
    SDomainState state;
};

struct CDomainMap {
    int find(const int &key) __asm__("FUN_088defec");
    CDomain **at(int index) __asm__("FUN_088dec34");
    void clear() __asm__("FUN_088df1fc");
    int insert(const int &key, CDomain *const &domain) __asm__("FUN_088df414");
    int m_0[7];
};

struct CDomainHandler {
    static CDomainHandler *getInstance(int arg) __asm__("FUN_088dedf0");
    static void destroy() __asm__("FUN_088deb08");
    void construct(int arg) __asm__("FUN_088deda0");
    int constructDomains() __asm__("FUN_088df450");
    void requestDomain(int domain, int state) __asm__("FUN_088df748");

    int m_0;
    CDomainMap domains;
    int owner;
    int constructed;
};

#endif
