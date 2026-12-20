/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "COnOffPresCtrl.h"
#include "CDomainHandler.h"

extern const CHBTraceInfo tiInitNetwork __asm__("d_09d01d28");
extern const char sInitNetworkFailed[] __asm__("s_096a6da0");
extern const char sStartStartupTimer[] __asm__("s_096a6dd8");
extern const char sPowerStateStandby[] __asm__("s_096a6e00");
extern const char sRegionCodeFile[] __asm__("s_096a6e50");
extern const char sReadMode[] __asm__("s_096a6e74");
extern const char sRegionCode[] __asm__("s_096a6e78");

FILE *hbFopen(const char *path, const char *mode) __asm__("FUN_0804b778");
int hbFclose(FILE *f) __asm__("FUN_0804b98c");

inline void registerDevCtrl(COnOffPresCtrl *self, unsigned id)
{
    CDevCtrlListener *l = self;
    self->devCtrl->request(id, l);
}

inline void registerPersistence(COnOffPresCtrl *self, unsigned id)
{
    CPersistenceClient *c = self;
    self->broker->request(id, c);
}

inline void registerSound(COnOffPresCtrl *self, unsigned id)
{
    CSoundListener *l = self;
    registerSoundAttribute(self->sound, id, l);
}

inline void registerHMI(COnOffPresCtrl *self, unsigned id)
{
    CAttributeListener *l = self;
    addAttributeListener(self->notifier, id, l);
}

inline void registerKombi(COnOffPresCtrl *self, unsigned id)
{
    CKombiListener *l = self;
    registerKombiAttribute(self->kombi, id, l);
}

inline void registerHdd(COnOffPresCtrl *self, unsigned id)
{
    CHddListener *l = self;
    registerHddAttribute(self->hdd, id, l);
}

void COnOffPresCtrl::responseInitNetwork(bool success)
{
    CHBTrace t(&tiInitNetwork);
    if (success)
        COnOffProxy::init(0);
    else
        t.error(sInitNetworkFailed);
    t.info(sStartStartupTimer);
    startupTimer.start(startupTimeout, 1);
    t.info(sPowerStateStandby);
    CPowerStateListener *p = &static_cast<CPowerStateListener &>(*this);
    p->setPowerState(3);
    CListener *l = &static_cast<CListener &>(*this);
    l->setPowerState(3);
    devCtrl->setPowerState(2);
    devCtrl->setMode(0);
    devCtrl->setSpecial(0);
    registerHMI(this, 0xc000000d);
    registerHMI(this, 0x80000000);
    registerHMI(this, 0xc000000e);
    registerHMI(this, 0x80000002);
    registerKombi(this, 0xc0000003);
    registerKombi(this, 0xc0000002);
    registerKombi(this, 0xc0000016);
    registerSound(this, 0xc0000014);
    registerHdd(this, 0xc0000007);
    registerHdd(this, 0xc0000000);
    registerDevCtrl(this, 0xc0000002);
    registerDevCtrl(this, 0xc0000006);
    registerDevCtrl(this, 0xc0000007);
    registerDevCtrl(this, 0xc0000008);
    registerDevCtrl(this, 0xc000000d);
    domainHandler->constructDomains();
    clients->add(CHBString(sOnOffPresCtrl));
    registerPersistence(this, 0x80000000);
    registerPersistence(this, 0x80000002);
    registerPersistence(this, 0x80000001);
    registerPersistence(this, 0x80000003);
    registerPersistence(this, 0x80000005);
    fsm.start();
    CStarterHandler *starter = CStarterHandler::getInstance();
    starter->addListener(this, 20);
    starter->addListener(this, 23);
    starter->addListener(this, 25);
    starter->addListener(this, 24);
    broker->requestReadInt(3, 0x110013);
    broker->requestReadInt(3, 0x14002e);
    broker->requestReadData(3, 18);
    broker->requestReadInt(3, 0x130000);
    broker->requestReadData(1, 0x1000);
    broker->requestReadData(3, 0x120004);
    if (FILE *f = hbFopen(sRegionCodeFile, sReadMode))
        hbFclose(f);
    else {
        t.info(sRegionCode);
        broker->requestReadInt(3, 0x11000f);
    }
    CNaviSubSystem::start();
}
