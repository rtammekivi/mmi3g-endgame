#ifndef CDOMAINS_H
#define CDOMAINS_H

#pragma interface

#include "CDomainHandler.h"

class CSGEvent;

class CEventClient {
public:
    CEventClient();
    virtual ~CEventClient();
    virtual void processTimerEvent(const CSGEvent &event);
    int m_4[3];
};

class CHBTimer {
public:
    CHBTimer(CEventClient *client);
    ~CHBTimer();
    void stop() __asm__("FUN_08094a38");
    void start(int ms, int singleShot) __asm__("FUN_08094afc");
    int operator==(const CHBTimer &timer) const __asm__("FUN_080949b0");
    int m_0[4];
};

class CSGEvent {
public:
    int m_0[5];
    const CHBTimer *timer;
    int type;
    unsigned attribute;
};

void hbLock(const void *m) __asm__("FUN_0807c6b4");
void hbUnlock(const void *m) __asm__("FUN_0807c6cc");
int hbAtExit(void (*fn)()) __asm__("FUN_0804bfac");

struct CHBLockGuard {
    const void *m_lock;
    CHBLockGuard(const void *lock) : m_lock(lock) { hbLock(lock); }
#ifdef LOCK_GUARD_OUT_OF_LINE
    ~CHBLockGuard();
#else
    ~CHBLockGuard() { hbUnlock(m_lock); }
#endif
};

extern "C" void *memset(void *p, int c, unsigned n);
int hbOpen(const char *path, int flags, ...) __asm__("FUN_0804cc5c");
int hbRead(int fd, void *buf, unsigned size) __asm__("FUN_0804af98");
int hbClose(int fd) __asm__("FUN_0804d12c");
int hbSnprintf(char *buf, unsigned size, const char *fmt, ...) __asm__("FUN_080492f0");
void writeErrorMemory(const char *module, int id, const char *text, int a, int b) __asm__("FUN_09027c40");
void hbAssertWarn(int line, const char *file) __asm__("FUN_08084cfc");

class CPHDtcCollector {
public:
    static CPHDtcCollector *getInstance(const char *name) __asm__("FUN_0917d09c");
    static int start(const char *name) __asm__("FUN_0917d080");
};

class CPHSelfDiagnosisTrigger {
public:
    static CPHSelfDiagnosisTrigger *getInstance(const char *name) __asm__("FUN_091a4e34");
    static void release(const char *name) __asm__("FUN_091a4e60");
    void setTrigger(const int &trigger) __asm__("FUN_091a4f24");
};

class CPHDiagHdd {
public:
    static CPHDiagHdd *getInstance(const char *name) __asm__("FUN_09080c34");
    static void release(const char *name) __asm__("FUN_09080c60");
    static int start(const char *name) __asm__("FUN_09080c18");
};

class CDomainPostStartup : public CDomain {
public:
    CDomainPostStartup();
    virtual ~CDomainPostStartup();
    static CDomainPostStartup *getInstance() __asm__("FUN_088e6f90");
    static void DeleteThis() __asm__("FUN_088e70bc");
    virtual int construct(SDomainOwner *owner, int id) __asm__("FUN_088e727c");
    virtual int request(int state) __asm__("FUN_088e7108");
    virtual void setNotification() __asm__("FUN_088e7158");

    CPHDtcCollector *m_dtcCollector;
    CPHSelfDiagnosisTrigger *m_selfDiagnosisTrigger;
    CPHDiagHdd *m_diagHdd;
    int m_started;
};

class CDomainSupportPackage : public CDomain {
public:
    CDomainSupportPackage();
    virtual ~CDomainSupportPackage();
    static CDomainSupportPackage *getInstance() __asm__("FUN_088e7540");
    static void DeleteThis() __asm__("FUN_088e7634");
    virtual int construct(SDomainOwner *owner, int id) __asm__("FUN_088e793c");
    virtual int request(int state) __asm__("FUN_088e76dc");
    virtual int update() __asm__("FUN_088e7860");
    virtual void setNotification() __asm__("FUN_088e7674");

    int m_registered;
    int m_constructed;
    int m_80;
};

class CDomainSwdl : public CDomain, public CEventClient {
public:
    CDomainSwdl();
    virtual ~CDomainSwdl();
    static CDomainSwdl *getInstance() __asm__("FUN_088e7e14");
    virtual int construct(SDomainOwner *owner, int id) __asm__("FUN_088e7e94");
    virtual int update() __asm__("FUN_088e7be0");
    virtual void setNotification() __asm__("FUN_088e7b8c");
    virtual void processTimerEvent(const CSGEvent &event) __asm__("FUN_088e7c50");

    CHBTimer *m_timer;
};

class CTTSListener {
public:
    CTTSListener();
    virtual ~CTTSListener();
    virtual void processTTSEvent(const CSGEvent &event);
    int m_4[3];
};

class CTTSPresCtrl {
public:
    static CTTSPresCtrl *getInstance(const char *name) __asm__("FUN_08737b20");
    static void release(const char *name) __asm__("FUN_08737b7c");
    void registerAttribute(unsigned id, CTTSListener *listener) __asm__("FUN_08737bf4");
    int m_0[47];
    int m_state;
};

class CDomainSDS : public CDomain, public CEventClient, public CTTSListener {
public:
    CDomainSDS();
    virtual ~CDomainSDS();
    static CDomainSDS *getInstance() __asm__("FUN_088e85e4");
    static void DeleteThis() __asm__("FUN_088e8208");
    virtual int construct(SDomainOwner *owner, int id) __asm__("FUN_088e8670");
    virtual void setNotification() __asm__("FUN_088e8248");
    virtual void processTimerEvent(const CSGEvent &event) __asm__("FUN_088e82d4");
    virtual void processTTSEvent(const CSGEvent &event) __asm__("FUN_088e8370");

    CTTSPresCtrl *m_tts;
    int m_registered;
    CHBTimer *m_timer;
};

class CDomainCar : public CDomain, public CEventClient {
public:
    CDomainCar();
    virtual ~CDomainCar();
    static CDomainCar *getInstance() __asm__("FUN_088e8bcc");
    static void DeleteThis() __asm__("FUN_088e8998");
    virtual int construct(SDomainOwner *owner, int id) __asm__("FUN_088e8c58");
    virtual void setNotification() __asm__("FUN_088e8920");
    virtual void processTimerEvent(const CSGEvent &event) __asm__("FUN_088e89e4");

    int m_registered;
    CHBTimer *m_timer;
};

class CDomainInfo : public CDomain, public CEventClient {
public:
    CDomainInfo();
    virtual ~CDomainInfo();
    static CDomainInfo *getInstance() __asm__("FUN_088e90f0");
    static void DeleteThis() __asm__("FUN_088e8e58");
    virtual int construct(SDomainOwner *owner, int id) __asm__("FUN_088e917c");
    virtual void setNotification() __asm__("FUN_088e8e98");
    virtual void processTimerEvent(const CSGEvent &event) __asm__("FUN_088e8f08");

    int m_registered;
    CHBTimer *m_timer;
};

class CNaviListener {
public:
    CNaviListener();
    virtual ~CNaviListener();
    virtual void processNaviEvent(const CSGEvent &event);
    int m_4[3];
};

class CNavPresCtrl {
public:
    static CNavPresCtrl *getInstance(const char *name) __asm__("FUN_08711068");
    static void release(const char *name) __asm__("FUN_08711094");
    void registerAttribute(unsigned id, CNaviListener *listener) __asm__("FUN_087110f4");
    void unregisterAttribute(unsigned id, CNaviListener *listener) __asm__("FUN_08711108");
    int m_0[372];
    int m_stateOfOperation;
    int m_1492[86];
    int m_state;
};

class CDomainNav : public CDomain, public CNaviListener, public CEventClient {
public:
    CDomainNav();
    virtual ~CDomainNav();
    static CDomainNav *getInstance() __asm__("FUN_088e9844");
    static void DeleteThis() __asm__("FUN_088e93c0");
    virtual int construct(SDomainOwner *owner, int id) __asm__("FUN_088e98d0");
    virtual void setNotification() __asm__("FUN_088e9400");
    virtual void processNaviEvent(const CSGEvent &event) __asm__("FUN_088e9490");
    virtual void processTimerEvent(const CSGEvent &event) __asm__("FUN_088e9588");

    int m_registered;
    CNavPresCtrl *m_nav;
    CHBTimer *m_timer;
};

class CTelephonyPresCtrl {
public:
    static CTelephonyPresCtrl *getInstance(const char *name) __asm__("FUN_091b7230");
    static void release(const char *name) __asm__("FUN_091b728c");
    void registerAttribute(unsigned id, CDomainPhoneListener *listener) __asm__("FUN_091b7304");
    void unregisterAttribute(unsigned id, CDomainPhoneListener *listener) __asm__("FUN_091b7318");
};

class CDomainPhone : public CDomain, public CEventClient {
public:
    CDomainPhone();
    virtual ~CDomainPhone();
    static CDomainPhone *getInstance() __asm__("FUN_088e9e4c");
    static void DeleteThis() __asm__("FUN_088e9ed8");
    virtual int construct(SDomainOwner *owner, int id) __asm__("FUN_088e9f50");
    virtual void setNotification() __asm__("FUN_088e9bb0");
    virtual void processTimerEvent(const CSGEvent &event) __asm__("FUN_088e9c44");

    int m_registered;
    CTelephonyPresCtrl *m_telephony;
    CHBTimer *m_timer;
};

class CDomainAddressbook : public CDomain, public CEventClient {
public:
    CDomainAddressbook();
    virtual ~CDomainAddressbook();
    static CDomainAddressbook *getInstance() __asm__("FUN_088ea4f4");
    static void DeleteThis() __asm__("FUN_088ea25c");
    virtual int construct(SDomainOwner *owner, int id) __asm__("FUN_088ea580");
    virtual void setNotification() __asm__("FUN_088ea29c");
    virtual void processTimerEvent(const CSGEvent &event) __asm__("FUN_088ea30c");

    int m_registered;
    CHBTimer *m_timer;
};

class CMediaListener {
public:
    CMediaListener();
    virtual ~CMediaListener();
    virtual void processMediaEvent(const CSGEvent &event);
    int m_4[3];
};

class CMMEPlayerPresCtrl {
public:
    static CMMEPlayerPresCtrl *getInstance(const char *name) __asm__("FUN_0918547c");
    static void release(CMMEPlayerPresCtrl *player) __asm__("FUN_091854c0");
    void registerAttribute(unsigned id, CMediaListener *listener) __asm__("FUN_09185508");
    void unregisterAttribute(unsigned id, CMediaListener *listener) __asm__("FUN_0918551c");
};

class CDomainMedia : public CDomain, public CMediaListener, public CEventClient {
public:
    CDomainMedia();
    virtual ~CDomainMedia();
    static CDomainMedia *getInstance() __asm__("FUN_088eabf8");
    static void DeleteThis() __asm__("FUN_088ea884");
    virtual int construct(SDomainOwner *owner, int id) __asm__("FUN_088eac88");
    virtual void setNotification() __asm__("FUN_088ea7c4");
    virtual void processMediaEvent(const CSGEvent &event) __asm__("FUN_088ea8d0");
    virtual void processTimerEvent(const CSGEvent &event) __asm__("FUN_088ea968");

    int m_registered;
    CMMEPlayerPresCtrl *m_player;
    CHBTimer *m_timer;
};

class CAudioListener {
public:
    CAudioListener();
    virtual ~CAudioListener();
    virtual void processAudioEvent(const CSGEvent &event);
    int m_4[3];
};

class CAudioManagementPresCtrl {
public:
    static CAudioManagementPresCtrl *getInstance(const char *name) __asm__("FUN_09131d3c");
    static void release(const char *name) __asm__("FUN_09131d68");
    void registerAttribute(unsigned id, CAudioListener *listener) __asm__("FUN_09131dc8");
    void unregisterAttribute(unsigned id, CAudioListener *listener) __asm__("FUN_09131ddc");
};

class CDomainTuner : public CDomain, public CAudioListener, public CEventClient {
public:
    CDomainTuner();
    virtual ~CDomainTuner();
    static CDomainTuner *getInstance() __asm__("FUN_088eb584");
    static void DeleteThis() __asm__("FUN_088eb000");
    virtual int construct(SDomainOwner *owner, int id) __asm__("FUN_088eb168");
    virtual int request(int state) __asm__("FUN_088eb040");
    virtual void setNotification() __asm__("FUN_088eb0bc");
    virtual void processAudioEvent(const CSGEvent &event) __asm__("FUN_088eb1ec");
    virtual void processTimerEvent(const CSGEvent &event) __asm__("FUN_088eb2cc");

    int m_registered;
    CAudioManagementPresCtrl *m_audio;
    CHBTimer *m_timer;
};

#endif
