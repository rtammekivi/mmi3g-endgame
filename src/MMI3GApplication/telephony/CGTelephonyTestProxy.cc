/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN17CTelRoleNamesListC1Ev=0x080642b0 _ZN17CTelRoleNamesListD1Ev=0x0804d4b0 _ZN20CTelephonyTestClientC1Ev=0x08421fe0 */
#include "../hb/CHBString.h"
#include "../hb/CHBTrace.h"

struct CConsoleCommand;
struct CConsoleArg;

void getArgInt(CConsoleCommand *command, CConsoleArg *argument, int *value) __asm__("FUN_0807c07c");
void getArgString(CConsoleCommand *command, CConsoleArg *argument, CHBString *value) __asm__("FUN_0807c09c");

enum { TELEPHONY_ATTRIBUTES = 34 };

class CTelRoleNamesList {
public:
    CTelRoleNamesList();
    ~CTelRoleNamesList();
    int count() const { return m_count; }
    const CHBString &operator[](int i) const __asm__("FUN_080643b4");

private:
    int m_count;
    int m_capacity;
    CHBString *m_data;
    CHBString m_default;
};

class CTelephonyTestClient {
public:
    CTelephonyTestClient();
    void *operator new(unsigned size) __asm__("FUN_0807e738");

private:
    int m_0[4];
};

class CSGTelephonyProxy {
public:
    static void availableRoleNames(CTelRoleNamesList &names) __asm__("FUN_0846f810");
    static CSGTelephonyProxy *createProxy(const char *roleName) __asm__("FUN_0846f874");
    static void destroyProxy(CSGTelephonyProxy *proxy) __asm__("FUN_0846f8e8");
    void requestNotification(unsigned id, CTelephonyTestClient *client) __asm__("FUN_0846f948");
    void requestInstance(unsigned char instanceId) __asm__("FUN_0846f9dc");
};

extern const CHBTraceInfo traceTelephonyCallbacks __asm__("d_09cdb660");
extern CConsoleCommand commandInitProxy __asm__("d_09cdb644");
extern CConsoleArg argumentRoleName __asm__("d_09cdb634");
extern CConsoleArg argumentInstanceId __asm__("d_09cdb624");
extern CTelephonyTestClient *telephonyTestClient __asm__("d_09a37790");
extern CSGTelephonyProxy *telephonyTestProxy __asm__("d_09cdb66c");
extern const unsigned telephonyAttributes[] __asm__("d_0950d6a4");
extern const char msgProxyNotFound[] __asm__("s_0950e2e0");
extern const char msgRoleName[] __asm__("s_0950e31c");
extern const char msgProxyCreated[] __asm__("s_0950e324");
extern const char msgProxyFailed[] __asm__("s_0950e338");

int initTelephonyTestProxy() __asm__("FUN_08422a10");
int initTelephonyTestProxy()
{
    CHBTrace trace(&traceTelephonyCallbacks);
    CHBString roleName;
    int instanceId;
    getArgString(&commandInitProxy, &argumentRoleName, &roleName);
    getArgInt(&commandInitProxy, &argumentInstanceId, &instanceId);
    CTelRoleNamesList roleNames;
    CSGTelephonyProxy::availableRoleNames(roleNames);
    int i;
    for (i = 0; i < roleNames.count(); i++) {
        if (roleNames[i] == roleName)
            break;
    }
    if (i == roleNames.count()) {
        trace.error(msgProxyNotFound, roleName.c_str());
        for (int name = 0; name < roleNames.count(); name++)
            trace.error(msgRoleName, roleNames[name].c_str());
    } else {
        if (telephonyTestProxy)
            CSGTelephonyProxy::destroyProxy(telephonyTestProxy);
        telephonyTestProxy = CSGTelephonyProxy::createProxy(roleName.c_str());
        if (telephonyTestProxy) {
            trace.info(msgProxyCreated, roleName.c_str());
            telephonyTestClient = new CTelephonyTestClient();
            for (unsigned attribute = 0; attribute < TELEPHONY_ATTRIBUTES; attribute++)
                telephonyTestProxy->requestNotification(telephonyAttributes[attribute], telephonyTestClient);
            telephonyTestProxy->requestInstance(instanceId);
        } else {
            trace.error(msgProxyFailed);
        }
    }
    return 0;
}
