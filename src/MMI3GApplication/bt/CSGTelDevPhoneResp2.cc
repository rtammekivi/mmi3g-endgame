/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CTelNameVersionC1Ev=0x08f7c064 _ZN15CTelNameVersionD1Ev=0x08f7c0d0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CHBString.h"
#include "CSGTelDevPhone.h"
#include "CTelNameVersion.h"

extern const CHBTraceInfo traceTelDevPhone __asm__("d_09cddca4");
extern const char msgRespReadEmergencyNumbers[] __asm__("s_0952f204");

void CSGTelDevPhone::Resp_ReadEmergencyNumbers(const int &a, const int &b, const int &result, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgRespReadEmergencyNumbers, a, b, result, gcf);
    char *vt = *(char **)callbacks() + 0xfc;
    int code = (*(MapFn *)(*(char **)this + 0x1d0))(this, result, gcf);
    (*(CbFn4 *)(vt + 32))(callbacks(), &code, &a, &b);
}

extern const char msgRespRestoreFactorySettings[] __asm__("s_0952efdc");

void CSGTelDevPhone::Resp_RestoreFactorySettings(const int &result, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgRespRestoreFactorySettings, result, gcf);
    int code;
    if (gcf == 0) {
        switch (result) {
        case 0:
            code = 0;
            break;
        case 1:
            code = 1;
            break;
        case 2:
            code = 3;
            break;
        case 3:
            code = 5;
            break;
        case 4:
            code = 6;
            break;
        case 5:
            code = 5;
            break;
        default:
            code = 5;
            break;
        }
    } else {
        code = 5;
    }
    (*(CbFn1 *)(*(char **)callbacks() + 0x108))(callbacks(), &code);
}

typedef void (*CbFnNV)(void *, const int *, const CTelNameVersion *);

extern const char msgRespGetDriverInfo[] __asm__("s_0952ed50");

void CSGTelDevPhone::Resp_GetDriverInfo(const CHBString &name, const CHBString &version, const int &result, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgRespGetDriverInfo, name.c_str(), version.c_str(), result, gcf);
    CTelNameVersion nv;
    nv.m_name = name;
    nv.m_version = version;
    char *vt = *(char **)callbacks() + 0xfc;
    int code = (*(MapFn *)(*(char **)this + 0x1d0))(this, result, gcf);
    (*(CbFnNV *)(vt + 20))(callbacks(), &code, &nv);
}
