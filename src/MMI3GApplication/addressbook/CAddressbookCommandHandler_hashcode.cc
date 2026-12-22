/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CNaviContainerD1Ev=0x0855e270 _ZN15CAddressbookUrlC1Ev=0x085c0080 _ZN15CAddressbookUrlD1Ev=0x085c00f4 _ZN15CHBMemoryStreamC1Ev=0x0807dd08 _ZN15CHBMemoryStreamD1Ev=0x0807d524 _ZN16CAddressbookNameC1Ev=0x085bf8a4 _ZN16CAddressbookNameD1Ev=0x085bf930 _ZN16CAddressbookNaviC1Ev=0x085bfd98 _ZN16CAddressbookNaviD1Ev=0x085bfd48 _ZN17CAddressbookPhoneC1Ev=0x085bd1a8 _ZN17CAddressbookPhoneD1Ev=0x085bd210 _ZN19CAddressbookAddressC1Ev=0x085bf414 _ZN19CAddressbookAddressD1Ev=0x085bf4d0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CAddressbookEntry.h"

extern const CHBTraceInfo traceCAddressbookCommandHandlerCalcHashcode __asm__("d_09cff660");
extern const char s_096836f8[];
extern const char s_09683718[];

CHBOutputStream &operator<<(CHBOutputStream &stream, const CHBString &text) __asm__("FUN_08077954");
CHBOutputStream &operator<<(CHBOutputStream &stream, const unsigned &value) __asm__("FUN_0805e9f6");
CHBString locationText(const CNaviContainer &container) __asm__("FUN_085cfb5c");
long long hashcode(const char *data, unsigned size, unsigned long long polynomial) __asm__("FUN_08883dd0");

class CAddressbookCommandHandler {
public:
    static long long calcHashcode(const CAddressbookEntry &entry) __asm__("FUN_08883e58");
};

long long CAddressbookCommandHandler::calcHashcode(const CAddressbookEntry &entry)
{
    CHBTrace trace(&traceCAddressbookCommandHandlerCalcHashcode);
    CHBMemoryStream stream;
    CAddressbookName name;
    entry.name(name);
    CAddressbookUrl url;
    entry.url(url, 0);
    stream << name.lastName();
    stream << name.firstName();
    stream << name.title();
    stream << name.organization();
    stream << url.url();
    stream << url.email();
    unsigned i;
    CAddressbookPhone phone;
    for (i = 0; i < 5; i++) {
        entry.phone(phone, i);
        stream << phone.type();
        stream << phone.number();
    }
    CAddressbookAddress address;
    for (i = 0; i < 2; i++) {
        entry.address(address, i);
        stream << address.street();
        stream << address.city();
        stream << address.country();
        stream << address.postOfficeBox();
        stream << address.region();
        stream << address.postalCode();
        stream << address.houseNumber();
    }
    CAddressbookNavi navi;
    for (i = 0; i < 2; i++) {
        entry.navi(navi, i);
        if (trace.isEnabled(64))
            trace.debug(s_096836f8, i, navi.type(), locationText(navi.container()).c_str());
        stream << locationText(navi.container());
    }
    long long code = hashcode(stream.data(), stream.size(), 27);
    if (trace.isEnabled(64))
        trace.debug(s_09683718, entry.description().c_str(), code);
    return code;
}
