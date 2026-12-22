/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/bt -Isrc/MMI3GApplication/most -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN12CMostPayloadD1Ev=0x0807d524 */
#include "CHBTrace.h"
#include "CBTDeviceAddress.h"

enum ServiceClass {
    ServiceUnknown = 43,
    ServiceDialUp,
    ServiceFax,
    ServiceLan,
    ServiceSerial,
    ServicePhone = 80,
    ServicePhoneBook,
    ServiceAudio = 197,
    ServiceMessages = 199,
    ServiceObjectPush = 244,
};

enum ServiceAnswer {
    AnswerAccept,
    AnswerReject,
};

class CMostFunction {
public:
    int send() __asm__("FUN_08c6d43a");
};

class CConnectDeviceFunction : public CMostFunction {
public:
    int setAddress(const CMostPayload &address) __asm__("FUN_08f8540c");
    int setService(unsigned short service) __asm__("FUN_08f85464");
    int start() __asm__("FUN_08ff7774");
};

class CDisconnectDeviceFunction : public CMostFunction {
public:
    int setService(unsigned short service) __asm__("FUN_08f854bc");
    int start() __asm__("FUN_08ff7b54");
};

class CServiceResponseFunction : public CMostFunction {
public:
    int setService(unsigned short service) __asm__("FUN_08f85268");
    int setAddress(const CMostPayload &address) __asm__("FUN_08f852c0");
    int setAccepted(int accepted) __asm__("FUN_08f85318");
    int start() __asm__("FUN_08ff5c54");
};

class CConnectServiceFunction : public CMostFunction {
public:
    int setService(unsigned char service) __asm__("FUN_08f84fa8");
    int setInstance(unsigned char instance) __asm__("FUN_08f85000");
    int setAddress(const CMostPayload &address) __asm__("FUN_08f85058");
    int setUuid(const CMostPayload &uuid) __asm__("FUN_08f850b0");
    int start() __asm__("FUN_08ff498c");
};

class CDisconnectServiceFunction : public CMostFunction {
public:
    int setService(unsigned char service) __asm__("FUN_08f85108");
    int setInstance(unsigned char instance) __asm__("FUN_08f85160");
    int start() __asm__("FUN_08ff4d38");
};

class CHBLogDevBluetooth {
public:
    CConnectDeviceFunction *connectDevice() __asm__("FUN_08ff9456");
    CDisconnectDeviceFunction *disconnectDevice() __asm__("FUN_08ff946a");
    CServiceResponseFunction *serviceResponse() __asm__("FUN_08ff93ca");
    CConnectServiceFunction *connectService() __asm__("FUN_08ff9352");
    CDisconnectServiceFunction *disconnectService() __asm__("FUN_08ff9366");
};

class CGBluetoothDevProxy {
public:
    void notifyState(unsigned code) __asm__("FUN_08fb0a70");

private:
    int m_0[83];
};

class CGBluetoothDevCtrl {
public:
    void requestConnectDevice(const CBTDeviceAddress &address, const ServiceClass &service,
                              const unsigned char &instance) __asm__("FUN_08f8685c");
    void requestDisconnectDevice(const ServiceClass &service, const unsigned char &instance)
        __asm__("FUN_08f86b88");
    void requestAnswerServiceRequest(const CBTDeviceAddress &address, const ServiceClass &service,
                                     const unsigned char &instance, const ServiceAnswer &answer)
        __asm__("FUN_08f87c60");
    void requestConnectService(const CBTDeviceAddress &address, const CBTServiceUuid &uuid,
                               const ServiceClass &service, const unsigned char &instance) __asm__("FUN_08f88080");
    void requestDisconnectService(const ServiceClass &service, const unsigned char &instance)
        __asm__("FUN_08f883b4");

private:
    int isActive() __asm__("FUN_08f85974");

    int m_0[5];
    CGBluetoothDevProxy m_proxy;
    CHBLogDevBluetooth *m_device;
};

extern const CHBTraceInfo traceDevCtrl __asm__("d_09d76b84");
extern const int addressLength __asm__("d_09931394");
extern const char devCtrlSource[] __asm__("s_09938eb0");
extern const char connectDevice[] __asm__("s_099392a4");
extern const char connectInstance[] __asm__("s_09939310");
extern const char unexpectedClass[] __asm__("s_0993938c");
extern const char connectFailed[] __asm__("s_099393a8");
extern const char disconnectDevice[] __asm__("s_09939410");
extern const char disconnectInstance[] __asm__("s_0993946c");
extern const char disconnectFailed[] __asm__("s_099394ec");
extern const char answerRequest[] __asm__("s_0993a110");
extern const char answerInstance[] __asm__("s_0993a178");
extern const char unhandledClass[] __asm__("s_0993a1fc");
extern const char acceptName[] __asm__("s_0993a214");
extern const char rejectName[] __asm__("s_0993a21c");
extern const char unhandledAnswer[] __asm__("s_0993a224");
extern const char answerFailed[] __asm__("s_0993a250");
extern const char connectService[] __asm__("s_0993a2c4");
extern const char connectServiceInstance[] __asm__("s_0993a33c");
extern const char connectServiceFailed[] __asm__("s_0993a3b8");
extern const char disconnectService[] __asm__("s_0993a410");
extern const char disconnectServiceInstance[] __asm__("s_0993a464");
extern const char disconnectServiceFailed[] __asm__("s_0993a4e4");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbFatal(int line, const char *file, const char *text) __asm__("FUN_0807eea8");
const char *serviceClassName(ServiceClass service) __asm__("FUN_08f6d1b0");
const char *serviceAnswerName(ServiceAnswer answer) __asm__("FUN_093a4bd4");

void CGBluetoothDevCtrl::requestConnectDevice(const CBTDeviceAddress &address, const ServiceClass &service,
                                              const unsigned char &instance)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(connectDevice, address.toString().c_str(), serviceClassName(service), service, instance);

    CHBLogDevBluetooth *device = m_device;
    if (!device) {
        hbAssertFailed(496, devCtrlSource);
        goto fail;
    }
    if (!isActive() || address.length() <= 0)
        goto fail;

    device->connectDevice()->setAddress(address.payload());
    switch (service) {
    case ServicePhone:
        m_device->connectDevice()->setService((ServicePhone << 8) + instance);
        break;
    case ServicePhoneBook:
        m_device->connectDevice()->setService((ServicePhoneBook << 8) + instance);
        break;
    case ServiceAudio:
        m_device->connectDevice()->setService((ServiceAudio << 8) + instance);
        break;
    case ServiceObjectPush:
        if (instance >= 1 && instance <= 16) {
            m_device->connectDevice()->setService((ServiceObjectPush << 8) + instance);
        } else {
            trace.error(connectInstance, instance, 1, 16);
            m_proxy.notifyState(0x80000000);
            return;
        }
        break;
    case ServiceMessages:
        m_device->connectDevice()->setService((ServiceMessages << 8) + instance);
        break;
    case ServiceLan:
        m_device->connectDevice()->setService((ServiceLan << 8) + instance);
        break;
    case ServiceFax:
        m_device->connectDevice()->setService((ServiceFax << 8) + instance);
        break;
    case ServiceSerial:
        m_device->connectDevice()->setService((ServiceSerial << 8) + instance);
        break;
    case ServiceDialUp:
        m_device->connectDevice()->setService((ServiceDialUp << 8) + instance);
        break;
    default:
        hbFatal(550, devCtrlSource, unexpectedClass);
        break;
    }
    m_device->connectDevice()->start();
    m_device->connectDevice()->send();
    goto done;

fail:
    trace.error(connectFailed);
    m_proxy.notifyState(0x80000000);
done:;
}

void CGBluetoothDevCtrl::requestDisconnectDevice(const ServiceClass &service, const unsigned char &instance)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(disconnectDevice, serviceClassName(service), service, instance);

    CHBLogDevBluetooth *device = m_device;
    if (!device) {
        hbAssertFailed(571, devCtrlSource);
        goto fail;
    }
    if (!isActive())
        goto fail;

    switch (service) {
    case ServicePhone:
        device->disconnectDevice()->setService((ServicePhone << 8) + instance);
        break;
    case ServicePhoneBook:
        device->disconnectDevice()->setService((ServicePhoneBook << 8) + instance);
        break;
    case ServiceAudio:
        device->disconnectDevice()->setService((ServiceAudio << 8) + instance);
        break;
    case ServiceObjectPush:
        if (instance >= 1 && instance <= 16) {
            device->disconnectDevice()->setService((ServiceObjectPush << 8) + instance);
        } else {
            trace.error(disconnectInstance, instance, 1, 16);
            m_proxy.notifyState(0x80000003);
            return;
        }
        break;
    case ServiceMessages:
        device->disconnectDevice()->setService((ServiceMessages << 8) + instance);
        break;
    case ServiceLan:
        device->disconnectDevice()->setService((ServiceLan << 8) + instance);
        break;
    case ServiceFax:
        device->disconnectDevice()->setService((ServiceFax << 8) + instance);
        break;
    case ServiceSerial:
        device->disconnectDevice()->setService((ServiceSerial << 8) + instance);
        break;
    case ServiceDialUp:
        device->disconnectDevice()->setService((ServiceDialUp << 8) + instance);
        break;
    default:
        hbFatal(624, devCtrlSource, unexpectedClass);
        break;
    }
    m_device->disconnectDevice()->start();
    m_device->disconnectDevice()->send();
    goto done;

fail:
    trace.error(disconnectFailed);
    m_proxy.notifyState(0x80000003);
done:;
}

void CGBluetoothDevCtrl::requestAnswerServiceRequest(const CBTDeviceAddress &address, const ServiceClass &service,
                                                     const unsigned char &instance, const ServiceAnswer &answer)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(answerRequest, address.toString().c_str(), serviceClassName(service), instance,
               serviceAnswerName(answer));

    CHBLogDevBluetooth *device = m_device;
    if (!device) {
        hbAssertFailed(972, devCtrlSource);
        goto fail;
    }
    if (!isActive())
        goto fail;
    if (addressLength != address.length()) {
        hbAssertFailed(972, devCtrlSource);
        goto fail;
    }

    {
        device->serviceResponse()->setAddress(address.payload());
        CHBString answerName;
        switch (service) {
        case ServicePhone:
            m_device->serviceResponse()->setService((ServicePhone << 8) + instance);
            break;
        case ServicePhoneBook:
            m_device->serviceResponse()->setService((ServicePhoneBook << 8) + instance);
            break;
        case ServiceAudio:
            m_device->serviceResponse()->setService((ServiceAudio << 8) + instance);
            break;
        case ServiceObjectPush:
            if (instance >= 1 && instance <= 16) {
                m_device->serviceResponse()->setService((ServiceObjectPush << 8) + instance);
            } else {
                trace.error(answerInstance, instance, 1, 16);
                m_proxy.notifyState(0x8000000c);
                return;
            }
            break;
        case ServiceMessages:
            m_device->serviceResponse()->setService((ServiceMessages << 8) + instance);
            break;
        case ServiceLan:
            m_device->serviceResponse()->setService((ServiceLan << 8) + instance);
            break;
        case ServiceFax:
            m_device->serviceResponse()->setService((ServiceFax << 8) + instance);
            break;
        case ServiceSerial:
            m_device->serviceResponse()->setService((ServiceSerial << 8) + instance);
            break;
        case ServiceDialUp:
            m_device->serviceResponse()->setService((ServiceDialUp << 8) + instance);
            break;
        case ServiceUnknown:
            m_device->serviceResponse()->setService(0xffff);
            break;
        default:
            m_device->serviceResponse()->setService(0xffff);
            hbFatal(1031, devCtrlSource, unhandledClass);
            break;
        }
        switch (answer) {
        case AnswerAccept:
            m_device->serviceResponse()->setAccepted(1);
            answerName = acceptName;
            break;
        case AnswerReject:
            m_device->serviceResponse()->setAccepted(0);
            answerName = rejectName;
            break;
        default:
            hbFatal(1045, devCtrlSource, unhandledAnswer);
            m_device->serviceResponse()->setAccepted(0);
            break;
        }
        m_device->serviceResponse()->start();
        m_device->serviceResponse()->send();
    }
    goto done;

fail:
    trace.error(answerFailed);
    m_proxy.notifyState(0x8000000c);
done:;
}

void CGBluetoothDevCtrl::requestConnectService(const CBTDeviceAddress &address, const CBTServiceUuid &uuid,
                                               const ServiceClass &service, const unsigned char &instance)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(connectService, address.toString().c_str(), uuid.value(), serviceClassName(service), instance);

    CHBLogDevBluetooth *device = m_device;
    if (!device) {
        hbAssertFailed(1070, devCtrlSource);
        goto fail;
    }
    if (!isActive())
        goto fail;

    switch (service) {
    case ServicePhone:
        device->connectService()->setService(ServicePhone);
        break;
    case ServicePhoneBook:
        device->connectService()->setService(ServicePhoneBook);
        break;
    case ServiceAudio:
        device->connectService()->setService(ServiceAudio);
        break;
    case ServiceObjectPush:
        if (instance >= 1 && instance <= 16) {
            device->connectService()->setService(ServiceObjectPush);
        } else {
            trace.error(connectServiceInstance, instance, 1, 16);
            m_proxy.notifyState(0x8000000d);
            return;
        }
        break;
    case ServiceMessages:
        device->connectService()->setService(ServiceMessages);
        break;
    case ServiceLan:
        device->connectService()->setService(ServiceLan);
        break;
    case ServiceFax:
        device->connectService()->setService(ServiceFax);
        break;
    case ServiceSerial:
        device->connectService()->setService(ServiceSerial);
        break;
    case ServiceDialUp:
        device->connectService()->setService(ServiceDialUp);
        break;
    case ServiceUnknown:
        device->connectService()->setService(0xff);
        break;
    default:
        m_device->connectService()->setService(0xff);
        hbFatal(1127, devCtrlSource, unhandledClass);
        break;
    }
    m_device->connectService()->setInstance(instance);
    m_device->connectService()->setAddress(address.payload());
    m_device->connectService()->setUuid(uuid.payload());
    m_device->connectService()->start();
    m_device->connectService()->send();
    goto done;

fail:
    trace.error(connectServiceFailed);
    m_proxy.notifyState(0x8000000d);
done:;
}

void CGBluetoothDevCtrl::requestDisconnectService(const ServiceClass &service, const unsigned char &instance)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(disconnectService, serviceClassName(service), instance);

    CHBLogDevBluetooth *device = m_device;
    if (!device) {
        hbAssertFailed(1153, devCtrlSource);
        goto fail;
    }
    if (!isActive())
        goto fail;

    switch (service) {
    case ServicePhone:
        device->disconnectService()->setService(ServicePhone);
        break;
    case ServicePhoneBook:
        device->disconnectService()->setService(ServicePhoneBook);
        break;
    case ServiceAudio:
        device->disconnectService()->setService(ServiceAudio);
        break;
    case ServiceObjectPush:
        if (instance >= 1 && instance <= 16) {
            device->disconnectService()->setService(ServiceObjectPush);
        } else {
            trace.error(disconnectServiceInstance, instance, 1, 16);
            m_proxy.notifyState(0x8000000e);
            return;
        }
        break;
    case ServiceMessages:
        device->disconnectService()->setService(ServiceMessages);
        break;
    case ServiceLan:
        device->disconnectService()->setService(ServiceLan);
        break;
    case ServiceFax:
        device->disconnectService()->setService(ServiceFax);
        break;
    case ServiceSerial:
        device->disconnectService()->setService(ServiceSerial);
        break;
    case ServiceDialUp:
        device->disconnectService()->setService(ServiceDialUp);
        break;
    case ServiceUnknown:
        device->disconnectService()->setService(0xff);
        break;
    default:
        m_device->disconnectService()->setService(0xff);
        hbFatal(1210, devCtrlSource, unhandledClass);
        break;
    }
    m_device->disconnectService()->setInstance(instance);
    m_device->disconnectService()->start();
    m_device->disconnectService()->send();
    goto done;

fail:
    trace.error(disconnectServiceFailed);
    m_proxy.notifyState(0x8000000e);
done:;
}
