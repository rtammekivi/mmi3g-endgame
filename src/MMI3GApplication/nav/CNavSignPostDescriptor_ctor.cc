/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10CNavLinkIdC1Ej=0x08e37c7c _ZTV10CNavLinkId=0x0986983c _ZN22CNavSignPostDescriptorC1EisRK10CNavLinkIdRK9CHBString=0x08e33db0 _ZTV22CNavSignPostDescriptor=0x09868f54 */
#include "CHBString.h"

class CNavLinkId {
public:
    CNavLinkId(unsigned country);
    CNavLinkId(const CNavLinkId &link)
        : m_tile(link.m_tile), m_link(link.m_link), m_country(link.m_country), m_first(link.m_first),
          m_second(link.m_second)
    {
    }
    virtual void dump();

private:
    void setCountry(unsigned short country) __asm__("FUN_08e37c12");

    int m_tile;
    int m_link;
    int m_country;
    char m_first;
    char m_second;
};

CNavLinkId::CNavLinkId(unsigned country) : m_tile(0), m_link(0), m_country(0), m_first(0), m_second(0)
{
    setCountry(country);
}

class CNavSignPostDescriptor {
public:
    CNavSignPostDescriptor(int type, short direction, const CNavLinkId &link, const CHBString &text);
    virtual void dump();

private:
    int m_type;
    short m_direction;
    CNavLinkId m_link;
    CHBString m_text;
};

CNavSignPostDescriptor::CNavSignPostDescriptor(int type, short direction, const CNavLinkId &link, const CHBString &text)
    : m_type(type), m_direction(direction), m_link(link)
{
    m_text = text;
}
