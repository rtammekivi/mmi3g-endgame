/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CMetaItemaSERKS_=0x08f94230 */
#include "CHBString.h"

struct CMetaItem {
    CMetaItem &operator=(const CMetaItem &other);

    unsigned m_id;
    int m_type;
    CHBString m_val;
    long long m_number;
};

CMetaItem &CMetaItem::operator=(const CMetaItem &other)
{
    m_id = other.m_id;
    m_type = other.m_type;
    m_val = other.m_val;
    m_number = other.m_number;
    return *this;
}
