/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN15CAddressbookUrlC1Ev=0x085c0080 _ZN15CAddressbookUrlC1ERKS_=0x085c00ac _ZTV15CAddressbookUrl=0x0957c304 */
#include "CHBString.h"

#pragma interface
class CAddressbookUrl {
public:
    CAddressbookUrl();
    CAddressbookUrl(const CAddressbookUrl &other);
    virtual ~CAddressbookUrl();
    CAddressbookUrl &operator=(const CAddressbookUrl &other) __asm__("FUN_085c015c");
    void clear() __asm__("FUN_085c0234");

private:
    long long m_id;
    int m_type;
    CHBString m_url;
    CHBString m_email;
};

extern const char sEmpty[] __asm__("s_0957c314");

CAddressbookUrl::CAddressbookUrl() : m_id(0), m_type(0)
{
}

CAddressbookUrl::CAddressbookUrl(const CAddressbookUrl &other)
    : m_id(other.m_id), m_type(other.m_type), m_url(other.m_url), m_email(other.m_email)
{
}

CAddressbookUrl &CAddressbookUrl::operator=(const CAddressbookUrl &other)
{
    if (this != &other) {
        m_id = other.m_id;
        m_type = other.m_type;
        m_url = other.m_url;
        m_email = other.m_email;
    }
    return *this;
}

void CAddressbookUrl::clear()
{
    m_id = 0;
    m_type = 0;
    m_url = sEmpty;
    m_email = sEmpty;
}
