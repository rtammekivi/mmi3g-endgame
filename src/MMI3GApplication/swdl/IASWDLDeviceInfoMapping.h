#ifndef IASWDLDEVICEINFOMAPPING_H
#define IASWDLDEVICEINFOMAPPING_H

#pragma interface

class IASWDLDeviceInfo {
public:
    int deviceIndex(int address) __asm__("FUN_086c4f52");
    static int addUpdateAmount(int amount, int added) __asm__("FUN_086c4ff0");
};

#endif
