/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/bt -Isrc/MMI3GApplication/most -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN13CBTLinkPolicyC1Ev=0x08fafdc4 _ZN13CBTLinkPolicyD1Ev=0x08fafe14 _ZN15CHBStringVectorC1Ev=0x080642b0 _ZN15CHBStringVectorD1Ev=0x0804d4b0 */
#include "CHBTrace.h"
#include "CBTDeviceAddress.h"

struct CBTLinkPolicy {
    CBTLinkPolicy();
    ~CBTLinkPolicy();
    int masterSlave;
    int hold;
    int sniff;
    int park;
};

class CSGBluetooth {
public:
    static CSGBluetooth *attach(const char *name) __asm__("FUN_08fb28f4");
    static void listNames(class CHBStringVector &names) __asm__("FUN_08fb2890");
    int requestAnswerServiceRequest(class CBTSingleton *listener, const CBTDeviceAddress &device,
                                     const int &service, unsigned char instance, const int &answer)
        __asm__("FUN_08fb3108");
    void requestSetLinkPolicy(const CBTLinkPolicy &inbound, const CBTLinkPolicy &outbound)
        __asm__("FUN_08fb2f5c");
};

class CHBStringVector {
public:
    CHBStringVector();
    ~CHBStringVector();
    int count() const { return m_count; }
    const CHBString &operator[](int i) const __asm__("FUN_080643b4");

private:
    int m_count;
    int m_capacity;
    CHBString *m_data;
    CHBString m_default;
};

class CTestProxyMap {
public:
    int find(const int &role) const __asm__("FUN_08f8a1cc");
    int insert(const int &role, CSGBluetooth *const &proxy) __asm__("FUN_08f8a484");
    CSGBluetooth *const &valueAt(int i) const __asm__("FUN_08f89f8c");
};

class CHBTraceArg;

class CHBTraceCommand {
public:
    void getArg(const CHBTraceArg &arg, int &value) __asm__("FUN_0807c07c");
};

extern CTestProxyMap testProxies __asm__("d_09d77170");
extern const CBTDeviceAddress *pendingServiceDevice __asm__("d_09a5c8c8");
extern const CHBTraceInfo traceTest __asm__("d_09d77164");

extern CHBTraceCommand answerServiceCommand __asm__("d_09d76cec");
extern const CHBTraceArg answerServiceClass __asm__("d_09d76cdc");
extern const CHBTraceArg answerServiceInstance __asm__("d_09d76ccc");
extern const CHBTraceArg answerServiceAnswer __asm__("d_09d76cbc");
extern const char answerServiceInfo[] __asm__("s_0993c090");
extern const char answerServiceNotPending[] __asm__("s_0993c0f4");
extern const char answerServiceInvalidRole[] __asm__("s_0993c120");

extern CHBTraceCommand linkPolicyCommand __asm__("d_09d76e38");
extern const CHBTraceArg inboundSwitch __asm__("d_09d76e28");
extern const CHBTraceArg inboundHold __asm__("d_09d76e18");
extern const CHBTraceArg inboundSniff __asm__("d_09d76e08");
extern const CHBTraceArg inboundPark __asm__("d_09d76df8");
extern const CHBTraceArg outboundSwitch __asm__("d_09d76de8");
extern const CHBTraceArg outboundHold __asm__("d_09d76dd8");
extern const CHBTraceArg outboundSniff __asm__("d_09d76dc8");
extern const CHBTraceArg outboundPark __asm__("d_09d76db8");
extern const char linkPolicyInfo[] __asm__("s_0993c36c");
extern const char linkPolicyInvalidRole[] __asm__("s_0993c428");

CBTSingleton *testListener() __asm__("FUN_08f889ec");
const char *serviceClassName(int service) __asm__("FUN_08f6d1b0");
const char *serviceAnswerName(int answer) __asm__("FUN_093a4bd4");

CSGBluetooth *findTestProxy(int role) __asm__("FUN_08f8a4c0");
int answerServiceRequest(int role) __asm__("FUN_08f8add4");
int setLinkPolicy(int role) __asm__("FUN_08f8b218");

CSGBluetooth *findTestProxy(int role)
{
    CHBStringVector names;
    CSGBluetooth::listNames(names);
    if (role >= 0 && role < names.count()) {
        CSGBluetooth *proxy;
        int index = testProxies.find(role);
        if (index == -1) {
            proxy = CSGBluetooth::attach(names[role].c_str());
            testProxies.insert(role, proxy);
        } else {
            proxy = testProxies.valueAt(index);
        }
        return proxy;
    }
    return 0;
}

int answerServiceRequest(int role)
{
    CHBTrace trace(&traceTest);
    int serviceArg = 0;
    int instance = 0;
    int answerArg = 0;
    answerServiceCommand.getArg(answerServiceClass, serviceArg);
    answerServiceCommand.getArg(answerServiceInstance, instance);
    answerServiceCommand.getArg(answerServiceAnswer, answerArg);
    CSGBluetooth *proxy = findTestProxy(role);
    if (proxy) {
        if (pendingServiceDevice) {
            int service = serviceArg;
            int answer = answerArg;
            trace.info(answerServiceInfo, pendingServiceDevice->toString().c_str(), serviceClassName(service),
                       instance, serviceAnswerName(answer));
            proxy->requestAnswerServiceRequest(testListener(), *pendingServiceDevice, service, instance, answer);
        } else {
            trace.warning(answerServiceNotPending);
        }
    } else {
        trace.warning(answerServiceInvalidRole, role);
    }
    return 0;
}

int setLinkPolicy(int role)
{
    CHBTrace trace(&traceTest);
    int inSwitch = 0;
    int inHold = 0;
    int inSniff = 0;
    int inPark = 0;
    int outSwitch = 0;
    int outHold = 0;
    int outSniff = 0;
    int outPark = 0;
    linkPolicyCommand.getArg(inboundSwitch, inSwitch);
    linkPolicyCommand.getArg(inboundHold, inHold);
    linkPolicyCommand.getArg(inboundSniff, inSniff);
    linkPolicyCommand.getArg(inboundPark, inPark);
    linkPolicyCommand.getArg(outboundSwitch, outSwitch);
    linkPolicyCommand.getArg(outboundHold, outHold);
    linkPolicyCommand.getArg(outboundSniff, outSniff);
    linkPolicyCommand.getArg(outboundPark, outPark);
    CSGBluetooth *proxy = findTestProxy(role);
    if (proxy) {
        CBTLinkPolicy inbound;
        CBTLinkPolicy outbound;
        inbound.masterSlave = inSwitch != 0;
        inbound.hold = inHold != 0;
        inbound.sniff = inSniff != 0;
        inbound.park = inPark != 0;
        outbound.masterSlave = outSwitch != 0;
        outbound.hold = outHold != 0;
        outbound.sniff = outSniff != 0;
        outbound.park = outPark != 0;
        trace.info(linkPolicyInfo, inbound.masterSlave, inbound.hold, inbound.sniff, inbound.park,
                   outbound.masterSlave, outbound.hold, outbound.sniff, outbound.park);
        proxy->requestSetLinkPolicy(inbound, outbound);
    } else {
        trace.warning(linkPolicyInvalidRole, role);
    }
    return 0;
}
