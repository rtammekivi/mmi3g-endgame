/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CBthsInfoC1Ev=0x0913f994 _ZN9CBthsInfoD1Ev=0x0913fa50 */
#include "CBthsHmiCtrlClass.h"

class CBthsMutex {
public:
    int lock(int timeout) __asm__("FUN_080804bc");
    void unlock() __asm__("FUN_08080678");
};

const char *enumText(const CEnumName *table, int value) __asm__("FUN_08825140");

extern CBthsMutex bthsAvailableMutex __asm__("d_09cfca38");
extern unsigned char bthsAvailable __asm__("d_09a3baac");
extern const CEnumName telDevices[] __asm__("d_0965ed10");
extern const char emptyText[] __asm__("d_09659cb8");

extern const CHBTraceInfo traceOnEventBthsAvailable __asm__("d_09cfcad0");
extern const char msgOnEventBthsAvailable[] __asm__("s_0965bd60");
extern const char msgAvailableDevice[] __asm__("s_0965bd98");
extern const char msgAlreadyRegistered[] __asm__("s_0965bdd0");
extern const char msgBthsAvailableMask[] __asm__("s_0965be0c");

static inline bool isFree(const unsigned char &mask, const unsigned char &id)
{
    return !((mask >> (id - 1)) & 1);
}

static inline void setBit(unsigned char &mask, const unsigned char &id)
{
    mask |= 1 << (id - 1);
}

int CBthsHmiCtrl::disableCallForward(int condition, int service, int userData)
{
    return requestCallForward(condition, 2, emptyText, 0, service, 0, userData);
}

void CBthsHmiCtrl::onEventBthsAvailable(int available)
{
    CHBTrace trace(&traceOnEventBthsAvailable);
    trace.info(msgOnEventBthsAvailable, m_access.m_bthsId, available);
    bthsAvailableMutex.lock(-1);
    if (available) {
        if (isFree(bthsAvailable, m_access.m_bthsId)) {
            m_phoneState.m_lockState = 8;
            m_phoneState.m_localSimState = 0;
            m_phoneState.m_simState = 0;
            m_request.m_state = -1;
            m_phoneState.m_inconsistent = 0;
            m_request.m_userData = 0;
            setBit(bthsAvailable, m_access.m_bthsId);
            m_stub.notify(0xc000000c, 1);
            m_stub.notify(0xc0000007, 1);
            m_stub.notify(0xc0000003, 1);
            m_stub.notify(0xc0000005, 1);
            m_stub.notify(0xc0000006, 1);
            m_stub.notify(0xc0000008, 1);
            m_btStub.notify(0xc0000001, 1);
            m_stub.notify(0xc0000010, 1);
            m_phoneBook.start();
            m_sms.start();
            m_persistence.start();
            int deviceState = m_btStub.data().deviceTypeState();
            int device = m_btStub.data().deviceType();
            trace.info(msgAvailableDevice, m_access.m_bthsId, enumText(telDevices, device));
            if (deviceState != 2 || !convertSimState(device, m_phoneState.m_simState))
                m_phoneState.m_simState = 0;
        } else {
            trace.info(msgAlreadyRegistered, m_access.m_bthsId);
        }
    } else {
        notifyListeners(0xc0000000);
        releaseCalls(0);
        CBthsInfo info;
        info.m_hardwareNumber = emptyText;
        info.m_versionNumber = emptyText;
        info.m_serialNumber = emptyText;
        info.m_systemName = emptyText;
        info.m_softwareVersion = emptyText;
        info.m_partNumber = emptyText;
        bthsInfoEvent(info);
        bthsInfoReceived(CHBString(emptyText));
        m_stub.notify(0xc000000c, 0);
        m_stub.notify(0xc0000007, 0);
        m_stub.notify(0xc0000003, 0);
        m_stub.notify(0xc0000005, 0);
        m_stub.notify(0xc0000006, 0);
        m_stub.notify(0xc0000008, 0);
        m_btStub.notify(0xc0000001, 0);
        m_stub.notify(0xc0000010, 0);
        m_stub.notify(0xc0000013, 0);
        m_phoneBook.stop();
        m_sms.stop();
        m_persistence.stop();
        notifyListeners(0xc0000001);
        bthsAvailable &= ~(1 << (m_access.m_bthsId - 1));
    }
    trace.info(msgBthsAvailableMask, m_access.m_bthsId, bthsAvailable);
    bthsAvailableMutex.unlock();
}
