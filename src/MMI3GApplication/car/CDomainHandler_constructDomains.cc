/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CDomainHandler.h"

extern const CHBTraceInfo tiConstructDomains __asm__("d_09d01f00");
extern const char sDomainHandlerFile[] __asm__("s_096aa7dc");
extern const char sInsertTunerFailed[] __asm__("s_096aa7f0");
extern const char sInsertMediaFailed[] __asm__("s_096aa818");
extern const char sInsertAddressbookFailed[] __asm__("s_096aa840");
extern const char sInsertPhoneFailed[] __asm__("s_096aa86c");
extern const char sInsertNavFailed[] __asm__("s_096aa894");
extern const char sInsertInfoFailed[] __asm__("s_096aa8b8");
extern const char sInsertCarFailed[] __asm__("s_096aa8dc");
extern const char sInsertSdsFailed[] __asm__("s_096aa900");
extern const char sInsertSwdlFailed[] __asm__("s_096aa924");
extern const char sInsertSupportFailed[] __asm__("s_096aa948");

void hbCheckFailed(int line, const char *file, const char *text) __asm__("FUN_0807eea8");
class CTunerDomain : public CDomain {
};
CTunerDomain *getTunerDomain() __asm__("FUN_088eb584");
class CMediaDomain : public CDomain {
};
CMediaDomain *getMediaDomain() __asm__("FUN_088eabf8");
class CAddressbookDomain : public CDomain {
};
CAddressbookDomain *getAddressbookDomain() __asm__("FUN_088ea4f4");
class CPhoneDomain : public CDomain {
};
CPhoneDomain *getPhoneDomain() __asm__("FUN_088e9e4c");
class CNavDomain : public CDomain {
};
CNavDomain *getNavDomain() __asm__("FUN_088e9844");
class CInfoDomain : public CDomain {
};
CInfoDomain *getInfoDomain() __asm__("FUN_088e90f0");
class CCarDomain : public CDomain {
};
CCarDomain *getCarDomain() __asm__("FUN_088e8bcc");
class CSdsDomain : public CDomain {
};
CSdsDomain *getSdsDomain() __asm__("FUN_088e85e4");
class CSwdlDomain : public CDomain {
};
CSwdlDomain *getSwdlDomain() __asm__("FUN_088e7e14");
class CSupportDomain : public CDomain {
};
CSupportDomain *getSupportDomain() __asm__("FUN_088e7540");
class CSupport2Domain : public CDomain {
};
CSupport2Domain *getSupport2Domain() __asm__("FUN_088e6f90");

int CDomainHandler::constructDomains()
{
    CHBTrace t(&tiConstructDomains);
    domains.clear();
    CTunerDomain *tuner = getTunerDomain();
    tuner->construct(owner, 2);
    if (!domains.insert(2, tuner))
        hbCheckFailed(78, sDomainHandlerFile, sInsertTunerFailed);
    CMediaDomain *media = getMediaDomain();
    media->construct(owner, 3);
    if (!domains.insert(3, media))
        hbCheckFailed(83, sDomainHandlerFile, sInsertMediaFailed);
    CAddressbookDomain *addressbook = getAddressbookDomain();
    addressbook->construct(owner, 4);
    if (!domains.insert(4, addressbook))
        hbCheckFailed(88, sDomainHandlerFile, sInsertAddressbookFailed);
    CPhoneDomain *phone = getPhoneDomain();
    phone->construct(owner, 5);
    if (!domains.insert(5, phone))
        hbCheckFailed(93, sDomainHandlerFile, sInsertPhoneFailed);
    CNavDomain *nav = getNavDomain();
    nav->construct(owner, 6);
    if (!domains.insert(6, nav))
        hbCheckFailed(98, sDomainHandlerFile, sInsertNavFailed);
    CInfoDomain *info = getInfoDomain();
    info->construct(owner, 7);
    if (!domains.insert(7, info))
        hbCheckFailed(103, sDomainHandlerFile, sInsertInfoFailed);
    CCarDomain *car = getCarDomain();
    car->construct(owner, 8);
    if (!domains.insert(8, car))
        hbCheckFailed(108, sDomainHandlerFile, sInsertCarFailed);
    CSdsDomain *sds = getSdsDomain();
    sds->construct(owner, 10);
    if (!domains.insert(10, sds))
        hbCheckFailed(113, sDomainHandlerFile, sInsertSdsFailed);
    CSwdlDomain *swdl = getSwdlDomain();
    swdl->construct(owner, 11);
    if (!domains.insert(11, swdl))
        hbCheckFailed(118, sDomainHandlerFile, sInsertSwdlFailed);
    CSupportDomain *support = getSupportDomain();
    support->construct(owner, 2);
    if (!domains.insert(12, support))
        hbCheckFailed(123, sDomainHandlerFile, sInsertSupportFailed);
    CSupport2Domain *support2 = getSupport2Domain();
    support2->construct(owner, 13);
    if (!domains.insert(13, support2))
        hbCheckFailed(128, sDomainHandlerFile, sInsertSupportFailed);
    constructed = 1;
    return 1;
}
