#ifndef CDOMAINHANDLER_H
#define CDOMAINHANDLER_H

#include "CHBTrace.h"
#include "CStarterHandler.h"

class CDomainRequester {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void setTunerState(const int &state);
    virtual void setMediaState(const int &state);
    virtual void setAddressbookState(const int &state);
    virtual void setPhoneState(const int &state);
    virtual void setNavState(const int &state);
    virtual void setInfoState(const int &state);
    virtual void setCarState(const int &state);
    virtual void v12();
    virtual void setSdsState(const int &state);
    virtual void setSwdlState(const int &state);
    virtual void v15();
    virtual void setPostStartupState(const int &state);
    virtual void v17();
    virtual void responseDomain(const int &domain, const int &state);

    int m_4[27];
    int m_tunerState;
    int m_mediaState;
    const int &tunerState() const { return m_tunerState; }
    const int &mediaState() const { return m_mediaState; }
};

class CDomainPhoneListener {
public:
    int m_0[4];
};

struct SDomainOwner {
    char pad[536];
    CDomainRequester requester;
    char pad2[992 - 536 - 120];
    CDomainPhoneListener phoneListener;
    CDomainRequester *domainRequester() { return &requester; }
};

struct SDomainState {
    int pending;
    int started;
};

struct CPackageIdList {
    int count;
    int m_4[3];
    void resize(int n, const int &fill) __asm__("FUN_0806de7c");
    void clear()
    {
        register int none __asm__("r1") = 0;
        resize(0, (int)none);
    }
    void insert(int index, int n, const int *values) __asm__("FUN_0806dee8");
    void insert(int index, const int &value) { insert(index, 1, &value); }
    int *at(int index) __asm__("FUN_08073230");
};

struct CPackageMap {
    int count;
    int m_4[6];
    void clear() __asm__("FUN_086689c8");
    int insert(const int &key, const int &value) __asm__("FUN_088e6ce4");
    int *at(int index) __asm__("FUN_0865d038");
    int find(const int &key) __asm__("FUN_0865ff88");
    void set(const int &key, const int &value) __asm__("FUN_086650b4");
};

class CDomain : public CPackageListener {
public:
    CDomain();
    virtual ~CDomain();
    virtual void packageStateChanged(int package, int state) __asm__("FUN_088de640");
    virtual int packageState(int package);
    virtual int construct(SDomainOwner *owner, int id);
    virtual int request(int state) __asm__("FUN_088de384");
    virtual int deactivate();
    virtual int update() __asm__("FUN_088de4fc");
    virtual void setNotification();
    static void preRegister() __asm__("FUN_088de32c");

    CPackageIdList ids;
    CPackageMap packages;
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
    static CDomainHandler *getInstance(SDomainOwner *owner) __asm__("FUN_088dedf0");
    static void destroy() __asm__("FUN_088deb08");
    void construct(SDomainOwner *owner) __asm__("FUN_088deda0");
    int constructDomains() __asm__("FUN_088df450");
    void requestDomain(int domain, int state) __asm__("FUN_088df748");

    int m_0;
    CDomainMap domains;
    SDomainOwner *owner;
    int constructed;
};

#endif
