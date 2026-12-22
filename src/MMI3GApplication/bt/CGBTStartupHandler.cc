/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbFatal(int line, const char *file, const char *text) __asm__("FUN_0807eea8");

extern const char sourceFileStartupHandler[] __asm__("s_099371f8");
extern const char msgUnexpectedA[] __asm__("s_09937284");
extern const char msgUnexpectedB[] __asm__("s_099372a8");

class CGBTObject;

CGBTObject *startupObjectA(void *owner) __asm__("FUN_08ff9406");
CGBTObject *startupObjectB(void *owner) __asm__("FUN_08ff942e");
void startupSetA(CGBTObject *object, int mode) __asm__("FUN_08f82714");
int startupSetB(CGBTObject *object, int mode) __asm__("FUN_08f8298c");
void startupFinish(CGBTObject *object) __asm__("FUN_08c6d43a");

class CMostFunction {
public:
    int clearNotification() __asm__("FUN_08c5d4d0");
    int setNotification() __asm__("FUN_08c5d65c");
};

class CHBLogDevBluetooth {
public:
    CMostFunction *bdAddress() __asm__("FUN_08ff928a");
    CMostFunction *classOfDevice() __asm__("FUN_08ff9302");
    CMostFunction *userFriendlyName() __asm__("FUN_08ff9316");
    CMostFunction *passkeyRequired() __asm__("FUN_08ff932a");
    CMostFunction *serviceRequest() __asm__("FUN_08ff93b6");
    CMostFunction *translate() __asm__("FUN_08ff937a");
    CMostFunction *accessibleMode() __asm__("FUN_08ff933e");
    CMostFunction *securityMode() __asm__("FUN_08ff9406");
    CMostFunction *linkPolicy() __asm__("FUN_08ff941a");
    CMostFunction *connectionRole() __asm__("FUN_08ff942e");
    CMostFunction *inquiryMode() __asm__("FUN_08ff9492");
    CMostFunction *hwswInfo() __asm__("FUN_08ff94a6");
};

extern const CHBTraceInfo traceStartupHandler __asm__("d_09d76b6c");
extern const char bluetoothStatusInvalid[] __asm__("s_099371c8");
extern const char bluetoothStatusUnhandled[] __asm__("s_09937210");

class CGBTStartupHandler {
public:
    void setBluetoothStatus(int status) __asm__("FUN_08f82b6c");
    void applyA(int mode) __asm__("FUN_08f82f1c");
    void applyB(int mode) __asm__("FUN_08f82fc0");

private:
    int m_0;
    CHBLogDevBluetooth *m_device;
};

void CGBTStartupHandler::setBluetoothStatus(int status)
{
    CHBTrace trace(&traceStartupHandler);
    switch (status) {
    case 1:
        m_device->bdAddress()->setNotification();
        m_device->classOfDevice()->setNotification();
        m_device->userFriendlyName()->setNotification();
        m_device->passkeyRequired()->setNotification();
        m_device->serviceRequest()->setNotification();
        m_device->translate()->setNotification();
        m_device->accessibleMode()->setNotification();
        m_device->securityMode()->setNotification();
        m_device->linkPolicy()->setNotification();
        m_device->connectionRole()->setNotification();
        m_device->inquiryMode()->setNotification();
        m_device->hwswInfo()->setNotification();
        break;
    case 2:
        m_device->bdAddress()->clearNotification();
        m_device->classOfDevice()->clearNotification();
        m_device->userFriendlyName()->clearNotification();
        m_device->passkeyRequired()->clearNotification();
        m_device->serviceRequest()->clearNotification();
        m_device->translate()->clearNotification();
        m_device->accessibleMode()->clearNotification();
        m_device->securityMode()->clearNotification();
        m_device->linkPolicy()->clearNotification();
        m_device->connectionRole()->clearNotification();
        m_device->inquiryMode()->clearNotification();
        m_device->hwswInfo()->clearNotification();
        break;
    case 0:
        trace.error(bluetoothStatusInvalid);
        break;
    default:
        hbFatal(104, sourceFileStartupHandler, bluetoothStatusUnhandled);
        return;
    }
}

void CGBTStartupHandler::applyA(int mode)
{
    switch (mode) {
    case 0:
        startupSetA(startupObjectA(m_device), 0);
        break;
    case 1:
        startupSetA(startupObjectA(m_device), 1);
        break;
    case 2:
        startupSetA(startupObjectA(m_device), 2);
        break;
    case 3:
        startupSetA(startupObjectA(m_device), 3);
        break;
    default:
        hbFatal(181, sourceFileStartupHandler, msgUnexpectedA);
        return;
    }
    startupFinish(startupObjectA(m_device));
}

void CGBTStartupHandler::applyB(int mode)
{
    switch (mode) {
    case 0:
        startupSetB(startupObjectB(m_device), 0);
        break;
    case 1:
        startupSetB(startupObjectB(m_device), 1);
        break;
    default:
        hbFatal(198, sourceFileStartupHandler, msgUnexpectedB);
        return;
    }
    startupFinish(startupObjectB(m_device));
}
