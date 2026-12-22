/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN19CGMmeZoneControllerC2EPviPK9CHBString=0x083ff854 _ZTV18CGMmeDvdController=0x095023c0 _ZTV21CGMmeBrowseController=0x09502bfc _ZN16CDvdZoneListenerC1EP18CGMmeDvdControllerPK9CHBString=0x083f435c _ZN19CBrowseZoneListenerC1EP21CGMmeBrowseControllerPK9CHBString=0x083f5cb8 _ZN8CDvdCodeC1Ev=0x083f2cd0 _ZN18CGMmeDvdControllerC1EPviPK9CHBString=0x083f2cf8 _ZN21CGMmeBrowseControllerC1EPviPK9CHBString=0x083f55cc */
#pragma interface
#include "CHBString.h"

extern const unsigned long long noTitle __asm__("d_095023e4");

class CGMmeDvdController;
class CGMmeBrowseController;

class CGMmeZoneController {
public:
    CGMmeZoneController(void *zone, int api, const CHBString *name);
    virtual ~CGMmeZoneController();

    void *m_zone;
    int m_api;
};

struct CDvdCode {
    CDvdCode();

    short m_code;
};

struct CDvdZoneListener {
    CDvdZoneListener(CGMmeDvdController *owner, const CHBString *name);

    char m_data[332];
};

struct CBrowseZoneListener {
    CBrowseZoneListener(CGMmeBrowseController *owner, const CHBString *name);

    char m_data[148];
};

class CGMmeDvdController : public CGMmeZoneController {
public:
    CGMmeDvdController(void *zone, int api, const CHBString *name);
    virtual ~CGMmeDvdController();

    CDvdZoneListener m_listener;
    CDvdCode m_audioLanguage;
    int m_parentalLevel;
    CDvdCode m_country;
    unsigned long long m_title;
};

class CGMmeBrowseController : public CGMmeZoneController {
public:
    CGMmeBrowseController(void *zone, int api, const CHBString *name);
    virtual ~CGMmeBrowseController();

    CBrowseZoneListener m_listener;
    unsigned long long m_msid;
};

CGMmeDvdController::CGMmeDvdController(void *zone, int api, const CHBString *name)
    : CGMmeZoneController(zone, api, name), m_listener(this, name), m_title(noTitle)
{
}

CGMmeBrowseController::CGMmeBrowseController(void *zone, int api, const CHBString *name)
    : CGMmeZoneController(zone, api, name), m_listener(this, name), m_msid(0)
{
}
