#ifndef CSWDLDEVCTRL_H
#define CSWDLDEVCTRL_H

#include "CASWDownloadCtrlDataContainer.h"
#include "CSPSwdlDevCtrlDebug.h"

class CSWDLDevCtrl {
public:
    CHBString deviceName(int device) __asm__("FUN_08626168");
    void collectVersions(CHBString &name, int device, int &state, CSwdlStringList &modules,
                         CSwdlIntList &current, CSwdlIntList &target) __asm__("FUN_0862ad40");
    void requestGetDevices() __asm__("FUN_0862acf8");
    void requestGetDeviceName(const int &device) __asm__("FUN_086262c0");
    void requestGetModules(const unsigned char &device) __asm__("FUN_0862b64c");
    void requestGetVersions(const unsigned char &device, const unsigned char &module) __asm__("FUN_0862b3e0");
    void requestGetVersionsForDevice(const int &device) __asm__("FUN_0862b13c");

private:
    int m_0[124];
    CSPSwdlDevCtrlDebug m_stub;
};

CSwdlStringList collectDevices() __asm__("FUN_0862abcc");
CSwdlIntList collectModuleVersions(const unsigned char &device, const unsigned char &module) __asm__("FUN_0862b200");
CSwdlStringList collectModules(const unsigned char &device, CSwdlByteList &instances) __asm__("FUN_0862b43c");

#endif
