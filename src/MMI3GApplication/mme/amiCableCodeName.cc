/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

extern const char codeNoAmi[] __asm__("d_095e5b4c");
extern const char codeIpodWithUsb[] __asm__("d_095e5b60");
extern const char codeAux35[] __asm__("d_095e5b34");
extern const char codeIpodOld[] __asm__("d_095e5b90");
extern const char codeUsb[] __asm__("d_095e5b7c");
extern const char codeMtpWithUsb[] __asm__("d_095e5ba8");
extern const char codeZune[] __asm__("d_095e5b20");
extern const char codeCea2017[] __asm__("d_095e5c4c");
extern const char codeBluetooth[] __asm__("d_095e5bdc");
extern const char codeAuxAv[] __asm__("d_095e5bf4");
extern const char codeIpodVw[] __asm__("d_095e5bc4");
extern const char codeIpod[] __asm__("d_095e5c20");
extern const char codeUnknown[] __asm__("d_095e5c08");
extern const char codeNoMitsumi[] __asm__("d_095e5c34");
extern const char codeInvalid[] __asm__("d_095e5c64");

class CAmiDevice {
public:
    const char *amiCableCodeName(int code) __asm__("FUN_0876d568");
};

const char *CAmiDevice::amiCableCodeName(int code)
{
    switch (code) {
    case 0:
        return codeNoAmi;
    case 1:
        return codeIpodWithUsb;
    case 2:
        return codeAux35;
    case 3:
        return codeIpodOld;
    case 4:
        return codeUsb;
    case 6:
        return codeMtpWithUsb;
    case 7:
        return codeZune;
    case 8:
        return codeCea2017;
    case 9:
        return codeBluetooth;
    case 10:
        return codeAuxAv;
    case 11:
        return codeIpodVw;
    case 12:
        return codeIpod;
    case 254:
        return codeUnknown;
    case 255:
        return codeNoMitsumi;
    default:
        return codeInvalid;
    }
}
