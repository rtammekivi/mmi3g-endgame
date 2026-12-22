/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringD2Ev=0x08077774 _ZN18CHBCharacterStringC1ERKj=0x080784cc _ZN16CAddressbookNameC1Ev=0x085bf8a4 _ZN16CAddressbookNameD1Ev=0x085bf930 _ZN15CAddressbookUrlC1Ev=0x085c0080 _ZN15CAddressbookUrlD1Ev=0x085c00f4 _ZN17CAddressbookPhoneC1Ev=0x085bd1a8 _ZN17CAddressbookPhoneD1Ev=0x085bd210 _ZN19CAddressbookAddressC1Ev=0x085bf414 _ZN19CAddressbookAddressD1Ev=0x085bf4d0 _ZN16CAddressbookNaviC1Ev=0x085bfd98 _ZN16CAddressbookNaviD1Ev=0x085bfd48 _ZN14CNaviContainerD1Ev=0x0855e270 */

#include "CVCardParser.h"
#include "vCardText.h"

extern const char typePreferredText[] __asm__("s_09691890");
extern const char typeWorkText[] __asm__("s_0969189c");
extern const char typeHomeText[] __asm__("s_096918a8");
extern const char typeVoiceText[] __asm__("s_096918b4");
extern const char typeFaxText[] __asm__("s_096918c0");
extern const char typeMessageText[] __asm__("s_096918cc");
extern const char typeCellText[] __asm__("s_096918d8");
extern const char typePagerText[] __asm__("s_096918e4");
extern const char typeBbsText[] __asm__("s_096918f0");
extern const char typeModemText[] __asm__("s_096918fc");
extern const char typeCarText[] __asm__("s_09691908");
extern const char typeIsdnText[] __asm__("s_09691914");
extern const char typeVideoText[] __asm__("s_09691920");
extern const char backslashText[] __asm__("s_0969193c");
extern const char beginText[] __asm__("s_09691a48");
extern const char versionText[] __asm__("s_09691a58");
extern const char nameText[] __asm__("s_09691a68");
extern const char separatorText[] __asm__("s_09691a7c");
extern const char nameEndText[] __asm__("s_09691a80");
extern const char soundText[] __asm__("s_09691a88");
extern const char organizationText[] __asm__("s_09691aa8");
extern const char lineEndText[] __asm__("s_09691abc");
extern const char titleText[] __asm__("s_09691ac0");
extern const char emailText[] __asm__("s_09691ad8");
extern const char urlText[] __asm__("s_09691afc");
extern const char phoneText[] __asm__("s_09691b10");
extern const char valueText[] __asm__("s_09691b24");
extern const char addressText[] __asm__("s_09691b28");
extern const char workText[] __asm__("s_09691b40");
extern const char homeText[] __asm__("s_09691b48");
extern const char naviLocationText[] __asm__("s_09691b50");
extern const char endText[] __asm__("s_09691b84");

class CStep {
public:
    CStep(const int &step) : m_step(step) {}

private:
    const int &m_step;
};

static inline CHBStringIterator next(CHBStringIterator &it, CStep)
{
    return it++;
}

class CHBCharacterString : public CHBString {
public:
    CHBCharacterString(const unsigned &character);
};


static inline int hasType(unsigned type, int bit)
{
    return (type >> bit) & 1;
}

CHBString phoneTypeText(unsigned type, bool preferred)
{
    CHBString text;
    bool any = false;
    if (preferred) {
        text.append(CHBString(typePreferredText));
        any = true;
    }
    if (hasType(type, 1)) {
        text.append(CHBString(typeWorkText));
        any = true;
    }
    if (hasType(type, 2)) {
        text.append(CHBString(typeHomeText));
        any = true;
    }
    if (hasType(type, 3)) {
        text.append(CHBString(typeVoiceText));
        any = true;
    }
    if (hasType(type, 4)) {
        text.append(CHBString(typeFaxText));
        any = true;
    }
    if (hasType(type, 5)) {
        text.append(CHBString(typeMessageText));
        any = true;
    }
    if (hasType(type, 6)) {
        text.append(CHBString(typeCellText));
        any = true;
    }
    if (hasType(type, 7)) {
        text.append(CHBString(typePagerText));
        any = true;
    }
    if (hasType(type, 8)) {
        text.append(CHBString(typeBbsText));
        any = true;
    }
    if (hasType(type, 9)) {
        text.append(CHBString(typeModemText));
        any = true;
    }
    if (hasType(type, 10)) {
        text.append(CHBString(typeCarText));
        any = true;
    }
    if (hasType(type, 11)) {
        text.append(CHBString(typeIsdnText));
        any = true;
    }
    if (hasType(type, 12)) {
        text.append(CHBString(typeVideoText));
        any = true;
    }
    if (any)
        text = left(text, text.length() - 1);
    return text;
}

CHBString escapeText(const CHBString &text)
{
    CHBStringIterator it = text.begin();
    CHBString escaped;
    int step = 0;
    for (; it != text.end(); next(it, step)) {
        unsigned character = *it;
        switch (character) {
        case ',':
        case ':':
        case ';':
        case '\\':
            escaped += backslashText;
            break;
        }
        escaped += CHBCharacterString(character);
    }
    return escaped;
}

void writeVCard(const CAddressbookEntry &entry, CHBString &text)
{
    CAddressbookName name;
    CAddressbookUrl url;
    CAddressbookPhone phone;
    CAddressbookAddress address;
    CAddressbookNavi navi;
    int i;
    entry.name(name);
    entry.url(url, 0);
    text.append(CHBString(beginText) + versionText + nameText + escapeText(name.lastName()) +
                separatorText + escapeText(name.firstName()) + nameEndText + soundText +
                escapeText(name.lastNameSound()) + separatorText + escapeText(name.firstNameSound()) +
                nameEndText + organizationText + escapeText(name.organization()) + lineEndText +
                titleText + escapeText(name.title()) + lineEndText);
    text.append(emailText + escapeText(url.url()) + lineEndText + urlText +
                escapeText(url.email()) + lineEndText);
    for (i = 0; i < 5; i++) {
        entry.phone(phone, i);
        if (phone.number().length())
            text.append(phoneText + phoneTypeText(phone.type(), entry.preferredNumber() == i) + valueText +
                        escapeText(phone.number()) + lineEndText);
    }
    for (i = 0; i < 2; i++) {
        entry.address(address, i);
        if (address.city().length())
            text.append(CHBString(addressText) + (i == 0 ? workText : homeText) + valueText +
                        escapeText(address.postOfficeBox()) + separatorText + separatorText +
                        escapeText(address.street()) + separatorText + escapeText(address.city()) +
                        separatorText + escapeText(address.region()) + separatorText +
                        escapeText(address.postalCode()) + separatorText + escapeText(address.country()) +
                        lineEndText);
    }
    for (i = 0; i < 2; i++) {
        entry.navi(navi, i);
        if (!navi.container().isEmpty()) {
            CHBString location;
            encodeNaviLocation(navi.container(), location);
            text.append(CHBString(naviLocationText) + (i == 0 ? workText : homeText) + valueText +
                        location + lineEndText);
        }
    }
    text.append(CHBString(endText));
}
