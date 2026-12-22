/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZTV17CAddressbookPhone=0x0957c29c _ZTV17CAddressbookEntry=0x0957c2b0 _ZTV19CAddressbookAddress=0x0957c2d4 _ZTV16CAddressbookNavi=0x0957c2f4 _ZN17CAddressbookPhoneC1Ev=0x085bd1a8 _ZN17CAddressbookPhoneD1Ev=0x085bd210 _ZN19CAddressbookAddressC1Ev=0x085bf414 _ZN19CAddressbookAddressC1ERKS_=0x085bf44c _ZN19CAddressbookAddressD1Ev=0x085bf4d0 _ZN16CAddressbookNaviC1Ev=0x085bfd98 _ZN16CAddressbookNaviC1ERKS_=0x085bfe04 _ZN16CAddressbookNaviD1Ev=0x085bfd48 _ZN16CAddressbookNameC1Ev=0x085bf8a4 _ZN16CAddressbookNameD1Ev=0x085bf930 _ZN15CAddressbookUrlC1Ev=0x085c0080 _ZN15CAddressbookUrlD1Ev=0x085c00f4 _ZN14CNaviContainerC1Ev=0x085cfef0 _ZN14CNaviContainerC1ERKS_=0x0856a454 _ZN14CNaviContainerD1Ev=0x0855e270 _ZN17CAddressbookEntryC1Ev=0x085bf2b0 _ZN7CHBListI17CAddressbookPhoneEC1Ei=0x085bd474 _ZN7CHBListI17CAddressbookPhoneED1Ev=0x085bd638 _ZN7CHBListI19CAddressbookAddressEC1Ei=0x085bd4e4 _ZN7CHBListI19CAddressbookAddressED1Ev=0x085bd694 _ZN7CHBListI16CAddressbookNaviEC1Ei=0x085bd554 _ZN7CHBListI16CAddressbookNaviED1Ev=0x085bd6f0 _ZN7CHBListI15CAddressbookUrlEC1Ei=0x085bd5c8 _ZN7CHBListI15CAddressbookUrlED1Ev=0x085bd74c */
#pragma interface

#include "CAddressbookEntry.h"

extern const char s_noNumber[] __asm__("s_0957c2ac");
extern const char s_noDescription[] __asm__("s_0957c2d0");
extern const CHBString hbNullString __asm__("d_09a6b4c0");

CAddressbookPhone::CAddressbookPhone() : m_id(0), m_type(0)
{
}

void CAddressbookPhone::clear()
{
    m_id = 0;
    m_number = s_noNumber;
    m_type = 0;
}

CAddressbookAddress::CAddressbookAddress() : m_id(0), m_type(0)
{
}

CAddressbookAddress::CAddressbookAddress(const CAddressbookAddress &other)
    : m_id(other.m_id), m_type(other.m_type), m_street(other.m_street), m_city(other.m_city),
      m_country(other.m_country), m_postOfficeBox(other.m_postOfficeBox), m_32(other.m_32),
      m_region(other.m_region), m_postalCode(other.m_postalCode), m_houseNumber(other.m_houseNumber)
{
}

CAddressbookAddress &CAddressbookAddress::operator=(const CAddressbookAddress &other)
{
    if (this != &other) {
        m_id = other.m_id;
        m_type = other.m_type;
        m_street = other.m_street;
        m_city = other.m_city;
        m_country = other.m_country;
        m_postOfficeBox = other.m_postOfficeBox;
        m_32 = other.m_32;
        m_region = other.m_region;
        m_postalCode = other.m_postalCode;
        m_houseNumber = other.m_houseNumber;
    }
    return *this;
}

void CAddressbookAddress::clear()
{
    m_id = 0;
    m_type = 0;
    m_street = hbNullString;
    m_city = hbNullString;
    m_country = hbNullString;
    m_postOfficeBox = hbNullString;
    m_32 = hbNullString;
    m_region = hbNullString;
    m_postalCode = hbNullString;
    m_houseNumber = hbNullString;
}

CAddressbookNavi::CAddressbookNavi() : m_id(0), m_type(0), m_topDestination(0)
{
}

CAddressbookNavi::CAddressbookNavi(const CAddressbookNavi &other)
    : m_id(other.m_id), m_type(other.m_type), m_topDestination(other.m_topDestination),
      m_container(other.m_container)
{
}

CAddressbookEntry::CAddressbookEntry()
    : m_id(0), m_type(0), m_description(s_noDescription), m_voiceTag(-1), m_preferredNumber(0), m_phones(5),
      m_addresses(2), m_navis(2), m_urls(1)
{
    CAddressbookPhone phone;
    CAddressbookAddress address;
    CAddressbookNavi navi;
    CAddressbookUrl url;
    for (unsigned i = 0; i < 5; i++)
        m_phones.append(phone);
    for (unsigned i = 0; i < 2; i++)
        m_addresses.append(address);
    for (unsigned i = 0; i < 2; i++)
        m_navis.append(navi);
    m_urls.append(url);
}

CAddressbookEntry &CAddressbookEntry::operator=(const CAddressbookEntry &other)
{
    if (this != &other) {
        m_id = other.id();
        m_type = other.type();
        m_description = other.m_description;
        m_voiceTag = other.m_voiceTag;
        m_preferredNumber = other.m_preferredNumber;
        m_name = other.m_name;
        m_phones = other.m_phones;
        m_addresses = other.m_addresses;
        m_navis = other.m_navis;
        m_urls = other.m_urls;
    }
    return *this;
}

void CAddressbookEntry::clear()
{
    setId(0);
    setType(0);
    m_description = s_noDescription;
    m_voiceTag = -1;
    m_preferredNumber = 0;
    m_name.clear();
    int i;
    for (i = 0; i < m_phones.count(); i++)
        m_phones[i].clear();
    for (i = 0; i < m_addresses.count(); i++)
        m_addresses[i].clear();
    for (i = 0; i < m_navis.count(); i++)
        m_navis[i].clear();
    for (i = 0; i < m_urls.count(); i++)
        m_urls[i].clear();
}
