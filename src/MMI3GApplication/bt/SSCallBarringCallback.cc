/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN10BearerListC1Ev=0x084a85ac _ZN10BearerListD1Ev=0x084aae90 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo telephonyTrace __asm__("d_09cde7c8");
extern const char barringParams[] __asm__("d_09cde6e0");
extern const char actionKey[] __asm__("d_09cde6d0");
extern const char barringTypeKey[] __asm__("d_09cde6c0");
extern const char passwordKey[] __asm__("d_09cde6b0");
extern const char msgUnknownAction[] __asm__("s_0953aafc");
extern const char msgUnknownBarringType[] __asm__("s_0953ab0c");
extern const char msgNoProxy[] __asm__("s_0953ab20");

void getParam(const void *table, const void *key, int *value) __asm__("FUN_0807c07c");
void getStringParam(const void *table, const void *key, CHBString *value) __asm__("FUN_0807c09c");

enum Bearer { BEARER_VOICE, BEARER_DATA };
enum Action { ACTION_DEACTIVATE, ACTION_ACTIVATE, ACTION_QUERY };
enum BarringType { BARRING_ALL_OUTGOING = 0, BARRING_ALL_INCOMING = 3, BARRING_ALL = 5 };

class BearerList {
public:
    BearerList();
    ~BearerList();
    void append(const Bearer &bearer) __asm__("FUN_084c39d0");

private:
    int m_0[4];
};

class CSGTelephonyDevicePhoneProxy {
public:
    int requestCallBarring(void *owner, const Action &action, const BarringType &type, const CHBString &password, const BearerList &bearers)
        __asm__("FUN_084d88d4");
};

extern CSGTelephonyDevicePhoneProxy *phoneProxy __asm__("d_09a37944");
extern void *phoneConsumer __asm__("d_09cde7d4");

int ssCallBarringCallback() __asm__("FUN_084c39ec");

int ssCallBarringCallback()
{
    CHBTrace trace(&telephonyTrace);
    if (phoneProxy && phoneConsumer) {
        int actionParam = -1;
        int typeParam = -1;
        CHBString password;
        BearerList bearers;
        getParam(barringParams, actionKey, &actionParam);
        getParam(barringParams, barringTypeKey, &typeParam);
        getStringParam(barringParams, passwordKey, &password);
        Action action;
        BarringType type;
        switch (actionParam) {
        case 0:
            action = ACTION_ACTIVATE;
            break;
        case 1:
            action = ACTION_DEACTIVATE;
            break;
        case 2:
            action = ACTION_QUERY;
            break;
        default:
            trace.info(msgUnknownAction);
        }
        switch (typeParam) {
        case 0:
            type = BARRING_ALL_OUTGOING;
            break;
        case 1:
            type = BARRING_ALL_INCOMING;
            break;
        case 2:
            type = BARRING_ALL;
            break;
        default:
            trace.info(msgUnknownBarringType);
        }
        bearers.append(BEARER_VOICE);
        bearers.append(BEARER_DATA);
        phoneProxy->requestCallBarring(phoneConsumer, action, type, password, bearers);
    } else {
        trace.info(msgNoProxy);
    }
    return 0;
}
