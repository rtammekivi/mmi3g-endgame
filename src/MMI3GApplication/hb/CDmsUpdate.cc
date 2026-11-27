/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CDmsWhereC1ERKS_=0x08328cd8 _ZN10CDmsUpdateC1ERKS_=0x08332da0 */
#include "CHBString.h"

struct CDmsWhere {
    CDmsWhere(const CDmsWhere &where);
    CDmsWhere &operator=(const CDmsWhere &where) __asm__("FUN_0832900c");
    int m_0[2];
};

class CDmsUpdate {
public:
    CDmsUpdate(const CDmsUpdate &update);
    CDmsUpdate &operator=(const CDmsUpdate &update) __asm__("FUN_08332dec");

private:
    unsigned m_flags;
    CHBString m_filter;
    CHBString m_extra;
    CDmsWhere m_where;
    int m_count;
};

CDmsUpdate::CDmsUpdate(const CDmsUpdate &update)
    : m_flags(update.m_flags), m_filter(update.m_filter), m_extra(update.m_extra), m_where(update.m_where),
      m_count(update.m_count)
{
}

CDmsUpdate &CDmsUpdate::operator=(const CDmsUpdate &update)
{
    if (this != &update) {
        m_flags = update.m_flags;
        m_filter = update.m_filter;
        m_extra = update.m_extra;
        m_where = update.m_where;
        m_count = update.m_count;
    }
    return *this;
}
