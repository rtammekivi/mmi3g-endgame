/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/gcf */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 memset=0x0804b7cc */
#include "CHBTrace.h"
#include "CHBString.h"

extern "C" void *memset(void *dst, int value, unsigned size);

struct CGapParameter {
    const char *m_name;
    int m_type;
    const char *m_text;
    int m_value;
};

class CtemicscpCallback;

class CbssGapApi {
public:
    int serviceConnect(CtemicscpCallback *cookie, const CHBString &address, const CHBString &instance,
                       const CHBString &service, unsigned short profile) __asm__("FUN_0922abc4");
    int serviceDisconnect(CtemicscpCallback *cookie, const CHBString &address, const CHBString &instance,
                          const CHBString &service, unsigned short profile) __asm__("FUN_0922ad20");

private:
    int request(CtemicscpCallback *cookie, const char *name, CGapParameter *parameters, int count)
        __asm__("FUN_09229adc");
};

extern const CHBTraceInfo traceGapApi __asm__("d_09d83528");
extern const char sBssGapServiceConnect[] __asm__("s_099e75e4");
extern const char sBssGapServiceDisconnect[] __asm__("s_099e75fc");
extern const char sAddress[] __asm__("s_099e82f0");
extern const char sService[] __asm__("s_099e85a8");
extern const char sDataCtrl[] __asm__("s_099e85b0");
extern const char sMediaCtrl[] __asm__("s_099e85bc");
extern const char sRcCtrl[] __asm__("s_099e85c8");
extern const char sPhoneCtrl[] __asm__("s_099e85d0");
extern const char sDevice[] __asm__("s_099e85dc");
extern const char sInstance[] __asm__("s_099e85e4");

static inline const char *controlDevice(unsigned short profile)
{
    int id = profile >> 8;
    if (id == 248)
        return sDataCtrl;
    if (id == 44)
        return sMediaCtrl;
    if (id == 45)
        return sRcCtrl;
    if (id == 46)
        return sPhoneCtrl;
    if (id == 47)
        return sMediaCtrl;
    if (id == 199)
        return sRcCtrl;
    return sPhoneCtrl;
}

int CbssGapApi::serviceConnect(CtemicscpCallback *cookie, const CHBString &address, const CHBString &instance,
                               const CHBString &service, unsigned short profile)
{
    CHBString device(controlDevice(profile));
    CGapParameter parameters[4];
    memset(&parameters[0], 0, sizeof parameters[0]);
    parameters[0].m_name = sDevice;
    parameters[0].m_type = 2;
    memset(&parameters[1], 0, sizeof parameters[1]);
    parameters[1].m_name = sInstance;
    parameters[1].m_type = 2;
    memset(&parameters[2], 0, sizeof parameters[2]);
    parameters[2].m_name = sAddress;
    parameters[2].m_type = 2;
    memset(&parameters[3], 0, sizeof parameters[3]);
    parameters[3].m_name = sService;
    parameters[3].m_type = 2;
    parameters[0].m_text = device.c_str();
    parameters[1].m_text = instance.c_str();
    parameters[2].m_text = address.c_str();
    parameters[3].m_text = service.c_str();
    CHBTrace trace(&traceGapApi);
    return request(cookie, sBssGapServiceConnect, parameters, 4);
}

int CbssGapApi::serviceDisconnect(CtemicscpCallback *cookie, const CHBString &address, const CHBString &instance,
                               const CHBString &service, unsigned short profile)
{
    CHBString device(controlDevice(profile));
    CGapParameter parameters[4];
    memset(&parameters[0], 0, sizeof parameters[0]);
    parameters[0].m_name = sDevice;
    parameters[0].m_type = 2;
    memset(&parameters[1], 0, sizeof parameters[1]);
    parameters[1].m_name = sInstance;
    parameters[1].m_type = 2;
    memset(&parameters[2], 0, sizeof parameters[2]);
    parameters[2].m_name = sAddress;
    parameters[2].m_type = 2;
    memset(&parameters[3], 0, sizeof parameters[3]);
    parameters[3].m_name = sService;
    parameters[3].m_type = 2;
    parameters[0].m_text = device.c_str();
    parameters[1].m_text = instance.c_str();
    parameters[2].m_text = address.c_str();
    parameters[3].m_text = service.c_str();
    CHBTrace trace(&traceGapApi);
    return request(cookie, sBssGapServiceDisconnect, parameters, 4);
}
