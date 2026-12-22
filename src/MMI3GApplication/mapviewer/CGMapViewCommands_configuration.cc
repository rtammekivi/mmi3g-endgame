/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 atexit=0x0804bfac _ZN9CHBStringC1ERKS_=0x08078b38 _ZN16CNavDeviceClientC2Ev=0x08108aec _ZN16CNavDeviceClientD2Ev=0x08108b10 _ZTV23CNavDeviceAnswerIgnorer=0x09834798 __tcf_0=0x08d44710 _ZGVZ19handleAcLineCommandvE6client=0x09d0f0a0 _ZZ19handleAcLineCommandvE6client=0x09d0f150 */
#pragma interface
#include "CGMapViewCommands.h"

extern CMapViewerRequest xMLCfgXMLOutputRequest __asm__("d_09d0d574");
extern const CMapViewerParameter xMLCfgXMLOutputHDDfile __asm__("d_09d0d564");
extern const CMapViewerParameter xMLCfgXMLOutputPathName __asm__("d_09d0d554");
extern const CMapViewerParameter xMLCfgXMLOutputMapViewType __asm__("d_09d0d544");
extern const CMapViewerResult xMLCfgXMLOutputResult __asm__("d_09d0d53c");
extern CMapViewerRequest xMLCfgXMLfileAccessRequest __asm__("d_09d0d520");
extern const CMapViewerParameter xMLCfgXMLfileAccessFAccess __asm__("d_09d0d510");
extern const CMapViewerResult xMLCfgXMLfileAccessResult __asm__("d_09d0d508");
extern CMapViewerRequest acLineCommandRequest __asm__("d_09d0d33c");
extern const CMapViewerParameter acLineCommandCommand __asm__("d_09d0d32c");
extern const CMapViewerResult acLineCommandResult __asm__("d_09d0d324");
extern const char textInvalidViewType[] __asm__("s_0983526c");
extern const char textInvalidPath[] __asm__("s_09835288");
extern const char textAccessOk[] __asm__("s_0983529c");
extern const char textInvalidAccess[] __asm__("s_098352a0");
extern const char textNavDevCtrl[] __asm__("s_098352b4");
extern const char textNoDeviceController[] __asm__("s_098352c0");

class CGMapViewXmlConfiguration {
public:
    int isPathValid(const char *path) __asm__("FUN_0935a320");
    void setOutput(int isHddFile, const CHBString &path) __asm__("FUN_0935a12c");
    int write(int viewType) __asm__("FUN_0935a40c");
    int setFileAccess(int access) __asm__("FUN_0935a42e");
};

extern CGMapViewXmlConfiguration mapViewXmlConfiguration __asm__("d_09d8b7dc");

class CNavDeviceClient {
public:
    CNavDeviceClient();
    virtual ~CNavDeviceClient();
    virtual void processEvent(const void *event) = 0;

private:
    int m_4[3];
};

class CNavDeviceAnswerIgnorer : public CNavDeviceClient {
public:
    CNavDeviceAnswerIgnorer() {}
    virtual ~CNavDeviceAnswerIgnorer() {}
    virtual void processEvent(const void *event);
};

class CNavDeviceController {
public:
    static CNavDeviceController *getInstance(const char *name) __asm__("FUN_08105b50");

    int sendAcLineCommand(CNavDeviceClient *client, const CHBString &command) __asm__("FUN_08105fb0");
};

int handleXMLCfgXMLOutput() __asm__("FUN_08d43f2c");

int handleXMLCfgXMLOutput()
{
    int isHddFile = 0;
    int viewType = 0;
    CHBString path;
    xMLCfgXMLOutputRequest.argument(xMLCfgXMLOutputHDDfile, isHddFile);
    xMLCfgXMLOutputRequest.argument(xMLCfgXMLOutputPathName, path);
    xMLCfgXMLOutputRequest.argument(xMLCfgXMLOutputMapViewType, viewType);
    if (mapViewXmlConfiguration.isPathValid(path.c_str()) == 1) {
        mapViewXmlConfiguration.setOutput(isHddFile, CHBString(path));
        if (mapViewXmlConfiguration.write(viewType) == 1)
            xMLCfgXMLOutputRequest.setResult(xMLCfgXMLOutputResult, CHBString(textOk));
        else
            xMLCfgXMLOutputRequest.setResult(xMLCfgXMLOutputResult, CHBString(textInvalidViewType));
    } else {
        xMLCfgXMLOutputRequest.setResult(xMLCfgXMLOutputResult, CHBString(textInvalidPath));
    }
    return 0;
}

int handleXMLCfgXMLfileAccess() __asm__("FUN_08d4404c");

int handleXMLCfgXMLfileAccess()
{
    int access = 0;
    xMLCfgXMLfileAccessRequest.argument(xMLCfgXMLfileAccessFAccess, access);
    if (mapViewXmlConfiguration.setFileAccess(access) == 1)
        xMLCfgXMLfileAccessRequest.setResult(xMLCfgXMLfileAccessResult, CHBString(textAccessOk));
    else
        xMLCfgXMLfileAccessRequest.setResult(xMLCfgXMLfileAccessResult, CHBString(textInvalidAccess));
    return 0;
}

int handleAcLineCommand() __asm__("FUN_08d44734");

int handleAcLineCommand()
{
    CHBString command;
    acLineCommandRequest.argument(acLineCommandCommand, command);
    CNavDeviceController *controller = CNavDeviceController::getInstance(textNavDevCtrl);
    if (controller) {
        static CNavDeviceAnswerIgnorer client;
        controller->sendAcLineCommand(&client, command);
        acLineCommandRequest.setResult(acLineCommandResult, CHBString(textOk));
    } else {
        acLineCommandRequest.setResult(acLineCommandResult, CHBString(textNoDeviceController));
    }
    return 0;
}
