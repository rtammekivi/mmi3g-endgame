/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZN18CHBClient_093d6fb8C2Ev=0x0808adb8 _ZN18CHBClient_093d6fb8D2Ev=0x0808addc _ZTV10CGSBNotCon=0x0997f86c _ZTV14CGGenLogDevReg=0x0997f880 _ZN10CGSBNotConC1EP14CGGenLogDevRegPKc=0x090389b0 _ZN10CGSBNotConD1Ev=0x09038a6c _ZN10CGSBNotConD0Ev=0x09038acc _ZN14CGGenLogDevRegC1EPKcP24CLogDevControllerFactoryRK10CBlockList=0x09038d14 _ZN14CGGenLogDevRegD1Ev=0x090390ac _ZN14CGGenLogDevRegD0Ev=0x0903901c _ZN20CLogDevControllerMapC1Ev=0x09038cfc _ZN20CLogDevControllerMapD1Ev=0x09038ca4 _ZN17CLogDevClientListC1Ev=0x09038b34 _ZN17CLogDevClientListD1Ev=0x0805f374 _ZN10CBlockListC1ERKS_=0x08085a24 _ZN10CBlockListD1Ev=0x0808588c _ZN20CCentralRegistryListC1ERKS_=0x08063318 _ZN20CCentralRegistryListD1Ev=0x0806318c */
#include "CGGenLogDevReg.h"

extern const CHBTraceInfo registryInfo __asm__("d_09d7d928");
extern const char registryFile[] __asm__("d_0997f890");
extern const char brokerErrorText[] __asm__("d_0997f8b0");
extern const char noRoleNameText[] __asm__("d_0997f8cc");
extern const char newControllerText[] __asm__("d_0997f8f0");
extern const char insertErrorText[] __asm__("d_0997f92c");
extern const char invalidRegistryText[] __asm__("d_0997f95c");
extern const char unexpectedText[] __asm__("d_0997f984");

CGSBNotCon::CGSBNotCon(CGGenLogDevReg *registry, const char *broker)
    : m_registry(registry), m_proxy(0), m_broker(broker)
{
    CHBTrace trace(&registryInfo);
    if (m_broker) {
        m_proxy = CServiceBrokerProxy::attach(m_broker);
        if (!m_proxy) {
            hbAssertFailed(45, registryFile);
            trace.error(brokerErrorText);
        } else {
            m_proxy->request(0xc0000000, this);
        }
    } else {
        hbAssertFailed(42, registryFile);
        trace.error(noRoleNameText);
    }
}

CGSBNotCon::~CGSBNotCon()
{
    if (!m_proxy) {
        hbAssertFailed(64, registryFile);
    } else {
        m_proxy = 0;
        if (!m_broker)
            hbAssertFailed(67, registryFile);
        else
            CServiceBrokerProxy::detach(m_broker, 1);
    }
}

void CGSBNotCon::processEvent(const CRegistryEvent &event)
{
    CHBTrace trace(&registryInfo);
    if (event.m_id == 0xc0000000 && m_proxy) {
        int state;
        CCentralRegistryList registry = m_proxy->registry(state);
        if (state == 2)
            m_registry->update(CCentralRegistryList(registry));
        else
            trace.error(invalidRegistryText);
    } else {
        trace.error(unexpectedText);
    }
}

CGGenLogDevReg::CGGenLogDevReg(const char *broker, CLogDevControllerFactory *factory, const CBlockList &blocks)
    : m_4(this, broker), m_76(factory), m_80(blocks)
{
}

CGGenLogDevReg::~CGGenLogDevReg()
{
    while (m_32.count() > 0) {
        delete m_32.at(0).m_controller;
        m_32.remove(0);
    }
}

CLogDevController *CGGenLogDevReg::regNewLogDevCtrl(unsigned short address)
{
    CHBTrace trace(&registryInfo);
    CLogDevController *controller = m_76->create(address);
    for (int i = 0; i < m_60.count(); i++) {
        void *client = m_60.at(i);
        controller->addClient(client);
    }
    trace.info(newControllerText, address);
    if (!m_32.insert(address, controller))
        trace.error(insertErrorText);
    return controller;
}

void CGGenLogDevReg::update(const CCentralRegistryList &registry)
{
    for (int i = 0; i < registry.count(); i++) {
        unsigned short address = registry[i].m_address;
        if (m_32.indexOf(address) == -1 && m_80.indexOf(address >> 8) != -1)
            regNewLogDevCtrl(address);
    }
}

int compareLogDevAddress(void *, const unsigned short &left, const unsigned short &right) __asm__("FUN_09038d78");
int compareLogDevAddress(void *, const unsigned short &left, const unsigned short &right)
{
    if (left > right)
        return -1;
    return left < right;
}

void copyLogDevControllers(CLogDevControllerEntry *to, const CLogDevControllerEntry *from, int count) __asm__("FUN_09039134");
void copyLogDevControllers(CLogDevControllerEntry *to, const CLogDevControllerEntry *from, int count)
{
    if ((to == 0 || from == 0 || count < 0) != 0) {
        hbAssertFailed(51, registryFile);
        return;
    }
    while (count-- > 0)
        to[count] = from[count];
}
