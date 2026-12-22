/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 */
#include "NADSmsPresentationController.h"

extern const CHBTraceInfo traceStoreText __asm__("d_09d055c4");
extern const CHBTraceInfo traceSendText __asm__("d_09d055b8");
extern const CHBTraceInfo traceConnectService __asm__("d_09d05558");
extern const CHBTraceInfo traceDisconnectService __asm__("d_09d0554c");
extern const CHBTraceInfo traceRespondService __asm__("d_09d0551c");
extern const char sStoreSmInNumberMsg[] __asm__("s_096eb5b8");
extern const char sSim[] __asm__("s_096eb5dc");
extern const char sMe[] __asm__("s_096eb5e0");
extern const char sWrongStorageTakingSim[] __asm__("s_096eb5e4");
extern const char sSendSmNumberMsg[] __asm__("s_096eb600");
extern const char sConnectToWithService[] __asm__("s_096eb620");
extern const char sDisconnectToWithService[] __asm__("s_096eb640");

extern CConsoleCommand storeTextCommand __asm__("d_09d053c0");
extern CConsoleArg storeTextNumber __asm__("d_09d053b0");
extern CConsoleArg storeTextMessage __asm__("d_09d053a0");
extern CConsoleArg storeTextStorage __asm__("d_09d05390");
extern CConsoleCommand sendTextCommand __asm__("d_09d05374");
extern CConsoleArg sendTextNumber __asm__("d_09d05364");
extern CConsoleArg sendTextMessage __asm__("d_09d05354");
extern CConsoleCommand connectCommand __asm__("d_09d05338");
extern CConsoleArg connectAddress __asm__("d_09d05328");
extern CConsoleArg connectService __asm__("d_09d05318");
extern CConsoleCommand disconnectCommand __asm__("d_09d052fc");
extern CConsoleArg disconnectAddress __asm__("d_09d052ec");
extern CConsoleArg disconnectService __asm__("d_09d052dc");
extern CConsoleCommand respondCommand __asm__("d_09d052c0");
extern CConsoleArg respondAddress __asm__("d_09d052b0");
extern CConsoleArg respondService __asm__("d_09d052a0");
extern CConsoleArg respondAccepted __asm__("d_09d05290");

int smsStoreText() __asm__("FUN_08960738");
int smsSendText() __asm__("FUN_08960890");
int smsConnectService() __asm__("FUN_08960954");
int smsDisconnectService() __asm__("FUN_08960a0c");
int smsRespondService() __asm__("FUN_08960ac4");

int smsStoreText()
{
    CHBTrace trace(&traceStoreText);
    CHBString number;
    CHBString message;
    CHBString storageName;
    getArgString(&storeTextCommand, &storeTextNumber, &number);
    getArgString(&storeTextCommand, &storeTextMessage, &message);
    getArgString(&storeTextCommand, &storeTextStorage, &storageName);
    if (trace.isEnabled(64))
        trace.debug(sStoreSmInNumberMsg, storageName.c_str(), number.c_str(), message.c_str());
    NADSmsPresentationController *controller = NADSmsPresentationController::instance();
    int storage;
    if (CHBString(sSim) == storageName) {
        storage = 1;
    } else if (CHBString(sMe) == storageName) {
        storage = 0;
    } else {
        trace.info(sWrongStorageTakingSim);
        storage = 1;
    }
    controller->storeText(number, message, storage);
    return 0;
}

int smsSendText()
{
    CHBTrace trace(&traceSendText);
    CHBString number;
    CHBString message;
    getArgString(&sendTextCommand, &sendTextNumber, &number);
    getArgString(&sendTextCommand, &sendTextMessage, &message);
    if (trace.isEnabled(64))
        trace.debug(sSendSmNumberMsg, number.c_str(), message.c_str());
    NADSmsPresentationController::instance()->sendText(number, message, 0);
    return 0;
}

int smsConnectService()
{
    CHBTrace trace(&traceConnectService);
    CHBString address;
    int argument;
    getArgString(&connectCommand, &connectAddress, &address);
    getArgInt(&connectCommand, &connectService, &argument);
    int service = argument;
    if (trace.isEnabled(64))
        trace.debug(sConnectToWithService, address.c_str(), service);
    NADSmsPresentationController::instance()->bluetooth().connect(address, service);
    return 0;
}

int smsDisconnectService()
{
    CHBTrace trace(&traceDisconnectService);
    CHBString address;
    int argument;
    getArgString(&disconnectCommand, &disconnectAddress, &address);
    getArgInt(&disconnectCommand, &disconnectService, &argument);
    int service = argument;
    if (trace.isEnabled(64))
        trace.debug(sDisconnectToWithService, address.c_str(), service);
    NADSmsPresentationController::instance()->bluetooth().disconnect(address, service);
    return 0;
}

int smsRespondService()
{
    CHBTrace trace(&traceRespondService);
    CHBString address;
    int service;
    int accepted;
    getArgString(&respondCommand, &respondAddress, &address);
    getArgInt(&respondCommand, &respondService, &service);
    getArgInt(&respondCommand, &respondAccepted, &accepted);
    NADSmsPresentationController *controller = NADSmsPresentationController::instance();
    int requested = service;
    controller->bluetooth().respond(address, requested, accepted > 0);
    return 0;
}
